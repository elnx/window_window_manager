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

#ifndef OHOS_ROSEN_WINDOW_SCENE_MOVE_RESAMPLER_H
#define OHOS_ROSEN_WINDOW_SCENE_MOVE_RESAMPLER_H

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <deque>
#include <mutex>
#include <sstream>
#include <string>

namespace OHOS {
namespace Rosen {

/**
 * Represents a move event with timestamp and position.
 */
struct MoveEvent {
    int64_t timeUs = 0;
    int32_t posX = 0;
    int32_t posY = 0;

    std::string ToString() const
    {
        std::ostringstream oss;
        oss << timeUs << ": (" << posX << ", " << posY << ")";
        return oss.str();
    }
};

/**
 * Parameters for One Euro Filter.
 */
struct FilterParam {
    double minCutoff;
    double beta;
    double dCutoff;
};

// Recommended OneEuroFilter parameters
const FilterParam DEFAULT_FILTER_PARAM = { 0.8, 0.005, 1.0 };

/**
 * One Euro Filter implementation for smoothing input signals.
 */
class OneEuroFilter {
public:
    explicit OneEuroFilter(const FilterParam& filterParam = DEFAULT_FILTER_PARAM) : filterParam_(filterParam) {}

    /**
     * Applies the One Euro Filter to the input value.
     * The filter adapts its smoothing rate based on the derivative magnitude.
     *
     * @param curTimeUs Current timestamp in microseconds.
     * @param curValue Current input value to be filtered.
     */
    double Filter(int64_t curTimeUs, double curValue)
    {
        constexpr int64_t RESET_TIME_US = 50 * 1000; // 50ms

        // Reset state on first input, timestamp reversal, or large time jump
        if (!initialized ||  curTimeUs <= preTimeUs || (curTimeUs - preTimeUs) > RESET_TIME_US) {
            initialized = true;
            preValue = curValue;
            preTimeUs = curTimeUs;
            preDeriv = 0;
            return curValue;
        }

        // Calculate time delta in seconds
        double dt = (curTimeUs - preTimeUs) / 1e6; // us to s
        // Protect against extremely small time deltas leading to huge noise
        if (dt < 1e-4) {
            dt = 1e-4;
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

    /**
     * Resets the filter state.
     */
    void Reset()
    {
        initialized = false;
        preTimeUs = 0;
        preValue = 0;
        preDeriv = 0;
    }

private:
    /**
     * Computes the smoothing factor α for a given cutoff frequency.
     */
    inline double Alpha(double cutoff, double dt) const
    {
        const double tau = 1.0 / (2.0 * M_PI * cutoff);
        return 1.0 / (1.0 + tau / dt);
    }

    /**
     * Applies a first-order low-pass filter.
     */
    inline double Lowpass(double prev, double curr, double alpha) const
    {
        return alpha * curr + (1.0 - alpha) * prev;
    }

    FilterParam filterParam_;
    bool initialized = false;
    int64_t preTimeUs = 0;
    double preValue = 0;
    double preDeriv = 0;
};

/**
 * Move Resampler that buffers move events and provides resampled positions
 * at requested timestamps using interpolation/extrapolation and One Euro Filtering.
 */
class MoveResampler {
public:
    MoveResampler(int64_t maxEventIntervalUs = 60 * 1000, // 60ms
                  const FilterParam& filterParam = DEFAULT_FILTER_PARAM)
        : maxEventIntervalUs_(maxEventIntervalUs), filterX_(filterParam), filterY_(filterParam) {}

    /**
     * Pushes a new pointer/move event into the buffer.
     * Old events outside of maxEventIntervalUs_ will be removed.
     *
     * @param timeUs Timestamp of the event in microseconds.
     * @param posX X coordinate of the event.
     * @param posY Y coordinate of the event.
     */
    void PushEvent(int64_t timeUs, int32_t posX, int32_t posY)
    {
        events_.push_back({ timeUs, posX, posY });
        CleanupOldEvents(timeUs);
    }

    /**
     * Samples the position at the specified target time using interpolation/extrapolation.
     * The sampled position is further smoothed using the One Euro Filter.
     *
     * @param targetTimeUs The target timestamp to sample at (in microseconds).
     * @return The resampled MoveEvent at the target time.
     */
    MoveEvent SampleAt(int64_t targetTimeUs)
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

    /**
     * Resets the resampler state, clearing all buffered events and filter states.
     */
    void Reset()
    {
        events_.clear();
        filterX_.Reset();
        filterY_.Reset();
    }

private:
    /**
     * Core sampling logic (no filtering). Produces an interpolated or extrapolated value.
     */
    std::pair<double, double> SampleAtInternal(int64_t targetTimeUs)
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

        // Otherwise: extrapolation using last known average velocity.
        return SampleWithLinearExtrapolation(targetTimeUs);
    }

    /**
     * Finds the index `i` such that: events_[i - 1].timeUs < target <= events_[i].timeUs
     * Guaranteed: events_.front().timeUs < target <= events_.back().timeUs
     */
    size_t FindInterpolationSegment(int64_t targetTimeUs) const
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
        return left; // index where events_[left] is the first >= target
    }

    /**
     * Samples the position at the specified target time using linear interpolation.
     */
    std::pair<double, double> SampleWithLinearInterpolation(int64_t targetTimeUs)
    {
        size_t idx = FindInterpolationSegment(targetTimeUs);

        const MoveEvent& prev = events_[idx - 1];
        const MoveEvent& next = events_[idx];

        double span = static_cast<double>(next.timeUs - prev.timeUs);
        if (span <= 0.0) {
            // Degenerate case: timestamps equal, fallback to next point
            return { static_cast<double>(next.posX), static_cast<double>(next.posY) };
        }

        double ratio = (static_cast<double>(targetTimeUs - prev.timeUs) / span);
        double x = prev.posX + ratio * (next.posX - prev.posX);
        double y = prev.posY + ratio * (next.posY - prev.posY);
        return { x, y };
    }

    /**
     * Samples the position at the specified target time using linear extrapolation.
     */
    std::pair<double, double> SampleWithLinearExtrapolation(int64_t targetTimeUs)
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

    /**
     * Samples the position at the specified target time using linear fitting.
     */
    std::pair<double, double> SampleWithLinearFitting(int64_t targetTimeUs)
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
        ffor (size_t i = startIdx; i < nEvents; ++i) {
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

    /**
     * Removes outdated events based on the current time window.
     */
    void CleanupOldEvents(int64_t currentTimeUs)
    {
        const int64_t threshold = currentTimeUs - maxEventIntervalUs_;
        while (!events_.empty() && events_.front().timeUs < threshold) {
            events_.pop_front();
        }
    }

    std::deque<MoveEvent> events_;
    int64_t maxEventIntervalUs_;
    OneEuroFilter filterX_;
    OneEuroFilter filterY_;
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_WINDOW_SCENE_MOVE_RESAMPLER_H
