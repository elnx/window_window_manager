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
#include <dequeue>
#include <mutex>

namespace OHOS {
namespace Rosen {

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

struct FilterParam {
    double fps;
    double minCutoff;
    double beta;
    double dCutoff;
};

const FilterParam DEFAULT_FILTER_PARAM = { 60.0, 0.8, 0.005, 1.0 }; // for 60fps

class OneEuroFilter {
public:
    OneEuroFilter(const FilterParam& filterParam = DEFAULT_FILTER_PARAM) : filterParam_(filterParam) {}

    double Filter(int64_t curTimeUs, double curValue)
    {
        constexpr int64_t RESET_TIME_US = 50 * 1000; // 50ms
        if (!initialized || (curTimeUs - preTimeUs) > RESET_TIME_US) {
            initialized = true;
            preValue = curValue;
            preTimeUs = curTimeUs;
            preDeriv = 0;
            return curValue;
        }

        double dt = (curTimeUs - preTimeUs) / 1e6; // us to s
        if (dt <= 0) {
            dt = 1e-6;
        }
        auto [_, minCutoff, beta, dCutoff] = GetParam(1.0 / dt);

        double curDeriv = (curValue - preValue) / dt;
        double filteredDeriv = Lowpass(preDeriv, curDeriv, Alpha(dCutoff, dt));
        double cutoff = minCutoff + beta * std::fabs(filteredDeriv);
        double filteredValue = Lowpass(preValue, curValue, Alpha(cutoff, dt));

        preValue = filteredValue;
        preDeriv = filteredDeriv;
        preTimeUs = curTimeUs;
        return filteredValue;
    }

private:
    inline double Alpha(double cutoff, double dt)
    {
        double tau = 1.0 / (2 * M_PI * cutoff);
        return 1.0 / (1.0 + tau / dt);
    }

    inline double Lowpass(double prev, double curr, double a)
    {
        return a * curr + (1 - a) * prev;
    }

    FilterParam GetParam(double curFps)
    {
        double scale = curFps / filterParam_.fps;
        return { .fps = curFps,
                 .minCutoff = filterParam_.minCutoff * scale,
                 .beta = filterParam_.beta * scale,
                 .dCutoff = filterParam_.dCutoff };
    }

    FilterParam filterParam_;
    int64_t preTimeUs = 0;
    double preValue = 0;
    double preDeriv = 0;
    bool initialized = false;
};

class MoveResampler {
public:
    MoveResampler(int64_t maxEventIntervalUs = 60 * 1000, const FilterParam& filterParam = DEFAULT_FILTER_PARAM)
        : maxEventIntervalUs_(maxEventIntervalUs), filterX_(filterParam), filterY_(filterParam)
    {
    }

    void PushEvent(int64_t timeUs, int32_t posX, int32_t posY)
    {
        events_.emplace_back({ timeUs, posX, posY });
        CleanupOldEvents(timeUs);
    }

    MoveEvent SampleAt(int64_t targetTimeUs)
    {
        auto [resampledX, resampledY] = SampleAtInternal(targetTimeUs);
        auto filteredX = filterX_.Filter(targetTimeUs, resampledX);
        auto filteredY = filterY_.Filter(targetTimeUs, resampledY);
        return { .timeUs = targetTimeUs,
                 .posX = static_cast<int32_t>(std::round(filteredX)),
                 .posY = static_cast<int32_t>(std::round(filteredY)) };
    }

private:
    std::pair<double, double> SampleAtInternal(int64_t targetTimeUs)
    {
        // Clear old events first
        CleanupOldEvents(targetTimeUs);

        if (events_.empty()) {
            return { 0.0, 0.0 };
        }

        if (events_.size() == 1 || targetTimeUs <= events_.front().timeUs) {
            return { static_cast<double>(events_.front().posX), static_cast<double>(events_.front().posY) };
        }

        if (targetTimeUs < events_.back().timeUs) {
            // Linear interpolation
            for (size_t i = 1; i < events_.size(); ++i) {
                if (targetTimeUs <= events_[i].timeUs) {
                    const MoveEvent& prevEvent = events_[i - 1];
                    const MoveEvent& nextEvent = events_[i];
                    double ratio = static_cast<double>(targetTimeUs - prevEvent.timeUs) /
                                   static_cast<double>(nextEvent.timeUs - prevEvent.timeUs);
                    double resampledX = prevEvent.posX + ratio * (nextEvent.posX - prevEvent.posX);
                    double resampledY = prevEvent.posY + ratio * (nextEvent.posY - prevEvent.posY);
                    return { resampledX, resampledY };
                }
            }
        } else {
            // Extrapolation by avg speed
            const MoveEvent& firstEvent = events_.front();
            const MoveEvent& lastEvent = events_.back();
            double dt = static_cast<double>(lastEvent.timeUs - firstEvent.timeUs) * 1e-6; // us to s
            if (dt <= 0) {
                dt = 1e-6;
            }
            double vx = static_cast<double>(lastEvent.posX - firstEvent.posX) / dt;
            double vy = static_cast<double>(lastEvent.posY - firstEvent.posY) / dt;
            double dtTarget = static_cast<double>(targetTimeUs - lastEvent.timeUs) * 1e-6;
            double resampledX = static_cast<double>(lastEvent.posX) + vx * dtTarget;
            double resampledY = static_cast<double>(lastEvent.posY) + vy * dtTarget;
            return { resampledX, resampledY };
        }

        // Fallback to last event, should not reach here
        return { static_cast<double>(events_.back().posX), static_cast<double>(events_.back().posY) };
    }

    void CleanupOldEvents(int64_t currentTimeUs)
    {
        while (!events_.empty() && (currentTimeUs - events_.front().timeUs) > maxEventIntervalUs_) {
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
