/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "move_resampler.h"

#include <algorithm>
#include <cmath>

namespace OHOS {
namespace Rosen {

double OneEuroFilter::Filter(int64_t curTimeUs, double curValue)
{
    constexpr int64_t RESET_TIME_US = 50 * 1000; // 50ms

    // Reset state on first input, timestamp reversal, or large time jump
    if (!initialized || curTimeUs <= preTimeUs || (curTimeUs - preTimeUs) > RESET_TIME_US) {
        initialized = true;
        preValue = curValue;
        preTimeUs = curTimeUs;
        preDeriv = 0;
        return curValue;
    }

    // Calculate time delta in seconds
    double dt = (curTimeUs - preTimeUs) / 1e6; // us to s
    // Protect against extremely small time deltas leading to huge noise
    constexpr double MIN_DT = 1e-4;
    if (dt < MIN_DT) {
        dt = MIN_DT;
    }

    const auto& [minCutoff, beta, dCutoff] = filterParam_;

    // Use previously filtered value for derivative estimation to reduce noise
    double rawDeriv = (curValue - preValue) / dt;

    // First-stage low-pass filter for derivative
    double filteredDeriv = Lowpass(preDeriv, rawDeriv, Alpha(dCutoff, dt));

    // Adaptive cutoff adjusts smoothing intensity based on motion speed
    double adaptiveCutoff = minCutoff + beta * std::fabs(filteredDeriv);

    // Second-stage low-pass filter for the actual value
    double filteredValue = Lowpass(preValue, curValue, Alpha(adaptiveCutoff, dt));

    preValue = filteredValue;
    preDeriv = filteredDeriv;
    preTimeUs = curTimeUs;
    return filteredValue;
}

double OneEuroFilter::Alpha(double cutoff, double dt) const
{
    // Protect against non-positive values
    constexpr double MIN_CUTOFF = 1e-6;
    if (cutoff < MIN_CUTOFF) {
        cutoff = MIN_CUTOFF;
    }
    constexpr double MIN_DT = 1e-4;
    if (dt < MIN_DT) {
        dt = MIN_DT;
    }

    const double tau = 1.0 / (2.0 * M_PI * cutoff);
    return 1.0 / (1.0 + tau / dt);
}

double OneEuroFilter::Lowpass(double prev, double curr, double alpha) const
{
    return alpha * curr + (1.0 - alpha) * prev;
}

void OneEuroFilter::Reset()
{
    initialized = false;
    preTimeUs = 0;
    preValue = 0;
    preDeriv = 0;
}

void MoveResampler::PushEvent(int64_t timeUs, int32_t posX, int32_t posY)
{
    events_.push_back({ timeUs, posX, posY });
    CleanupOldEvents(timeUs);
}

MoveEvent MoveResampler::SampleAt(int64_t targetTimeUs)
{
    auto [rawX, rawY] = SampleAtInternal(targetTimeUs);
    auto filteredX = filterX_.Filter(targetTimeUs, rawX);
    auto filteredY = filterY_.Filter(targetTimeUs, rawY);
    return {
        .timeUs = targetTimeUs,
        .posX = static_cast<int32_t>(std::round(filteredX)),
        .posY = static_cast<int32_t>(std::round(filteredY))
    };
}

void MoveResampler::Reset()
{
    events_.clear();
    filterX_.Reset();
    filterY_.Reset();
}

std::pair<double, double> MoveResampler::SampleAtInternal(int64_t targetTimeUs)
{
    // Clear old events first
    CleanupOldEvents(targetTimeUs);

    if (events_.empty()) {
        return { 0.0, 0.0 };
    }

    // Only one event available → no sampling, direct value return;
    // Or if target time is older than the earliest event → clamp to first event.
    if (events_.size() == 1 || targetTimeUs <= events_.front().timeUs) {
        const auto& e = events_.front();
        return { static_cast<double>(e.posX), static_cast<double>(e.posY) };
    }

    // If target time is inside the recorded range → linear interpolation.
    if (targetTimeUs < events_.back().timeUs) {
        return SampleWithLinearInterpolation(targetTimeUs);
    }

    // Otherwise: target time is newer than the latest event → extrapolation or fitting.
    return SampleWithLinearFitting(targetTimeUs);
}

size_t MoveResampler::FindInterpolationSegment(int64_t targetTimeUs) const
{
    size_t left = 1;
    size_t right = events_.size() - 1;

    while (left < right) {
        size_t mid = (left + right) / 2;
        if (events_[mid].timeUs < targetTimeUs) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

std::pair<double, double> MoveResampler::SampleWithLinearInterpolation(int64_t targetTimeUs) const
{
    size_t idx = FindInterpolationSegment(targetTimeUs);

    const MoveEvent& prev = events_[idx - 1];
    const MoveEvent& next = events_[idx];

    double span = static_cast<double>(next.timeUs - prev.timeUs);
    if (span <= 0.0) {
        // Degenerate case: timestamps equal, fallback to next point
        return { static_cast<double>(next.posX), static_cast<double>(next.posY) };
    }

    // To be optimized: Use average of last few points for 'prev' to reduce jitter
    double ratio = (static_cast<double>(targetTimeUs - prev.timeUs) / span);
    double x = prev.posX + ratio * (next.posX - prev.posX);
    double y = prev.posY + ratio * (next.posY - prev.posY);
    return { x, y };
}

std::pair<double, double> MoveResampler::SampleWithLinearExtrapolation(int64_t targetTimeUs) const
{
    const MoveEvent& older = events_.front();
    const MoveEvent& latest = events_.back();
    double dt = static_cast<double>(latest.timeUs - older.timeUs) * 1e-3; // us to ms
    if (dt <= 0.0) {
        // Invalid time delta, fallback to last event
        return { static_cast<double>(latest.posX), static_cast<double>(latest.posY) };
    }

    // Estimate velocity
    double vx = static_cast<double>(latest.posX - older.posX) / dt;
    double vy = static_cast<double>(latest.posY - older.posY) / dt;

    // Linear extrapolation
    double targetDt = static_cast<double>(targetTimeUs - latest.timeUs) * 1e-3;
    double x = static_cast<double>(latest.posX) + vx * targetDt;
    double y = static_cast<double>(latest.posY) + vy * targetDt;
    return { x, y };
}

std::pair<double, double> MoveResampler::SampleWithLinearFitting(int64_t targetTimeUs) const
{
    constexpr size_t MAX_EVENTS = 5;
    const size_t nEvents = events_.size();

    // Determine the start index for sampling the last MAX_EVENTS events
    const size_t startIdx = nEvents > MAX_EVENTS ? nEvents - MAX_EVENTS : 0;
    const size_t n = nEvents - startIdx;

    double sumT = 0.0;
    double sumX = 0.0;
    double sumY = 0.0;
    double sumTT = 0.0;
    double sumTX = 0.0;
    double sumTY = 0.0;

    // Accumulate sums for least squares calculation
    for (size_t i = startIdx; i < nEvents; ++i) {
        const auto& e = events_[i];
        const double t = static_cast<double>(e.timeUs);
        const double x = static_cast<double>(e.posX);
        const double y = static_cast<double>(e.posY);

        sumT += t;
        sumX += x;
        sumY += y;
        sumTT += t * t;
        sumTX += t * x;
        sumTY += t * y;
    }

    // Calculate denominator, avoid division by zero using small epsilon
    constexpr double EPSILON = 1e-9;
    double denom = n * sumTT - sumT * sumT;

    // All events have the same timestamp, fallback to last event
    if (std::abs(denom) < EPSILON) {
        const auto& e = events_.back();
        return { static_cast<double>(e.posX), static_cast<double>(e.posY) };
    }

    // Linear fitting coefficients for X and Y
    double aX = (n * sumTX - sumT * sumX) / denom;
    double bX = (sumX - aX * sumT) / n;
    double aY = (n * sumTY - sumT * sumY) / denom;
    double bY = (sumY - aY * sumT) / n;

    // Sample position at target time
    double x = aX * static_cast<double>(targetTimeUs) + bX;
    double y = aY * static_cast<double>(targetTimeUs) + bY;
    return { x, y };
}

void MoveResampler::CleanupOldEvents(int64_t currentTimeUs)
{
    const int64_t threshold = currentTimeUs - maxEventIntervalUs_;
    while (!events_.empty() && events_.front().timeUs < threshold) {
        events_.pop_front();
    }
}
} // namespace Rosen
} // namespace OHOS
