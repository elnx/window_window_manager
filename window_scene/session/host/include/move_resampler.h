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
#include <cstdint>
#include <cmath>
#include <dequeue>
#include <mutex>

namespace OHOS {
namespace Rosen {

struct MoveEvent {
    int64_t timeUs = 0;
    int32_t posX = 0;
    int32_t posY = 0;
};

class OneEuroFilter {
public:
    OneEuroFilter(const FilterParam& filterParam = {60.0, 0.8, 0.005, 1.0})
        : filterParam_(filterParam) {}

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
    struct FilterParam {
        double fps;
        double minCutoff;
        double beta;
        double dCutoff;
    };

    inline double Alpha(double cutoff, double dt)
    {
        double tau = 1.0 / (2 * M_PI * cutoff);
        return 1.0 / (1.0 + tau / dt);
    }

    inline double Lowpass(double prev, double curr, double a)
    {
        return a * curr + (1 - a) * prev;
    }

    inline FilterParam GetParam(double curFps)
    {
        double scale = curFps / filterParam_.fps;
        return FilterParam {
            .fps = curFps,
            .minCutoff = filterParam_.minCutoff * scale,
            .beta = filterParam_.beta * scale,
            .dCutoff = filterParam_.dCutoff
        };
    }

    FilterParam filterParam_;
    int64_t preTimeUs = 0;
    double preValue = 0;
    double preDeriv = 0;
    bool initialized = false;
};

class MoveResampler {
public:
    MoveResampler(const FilterParam& filterParam = {60.0, 0.8, 0.005, 1.0}, size_t maxBufferSize = 10)
        : filter_(filterParam), maxBufferSize_(maxBufferSize) {}

    void AddMoveEvent(int64_t timeUs, int32_t posX, int32_t posY)
    {
        events_.emplace_back({timeUs, posX, posY});
    }

    std::pair<double, double> SampleAt(int64_t targetTimeUs)
    {
        while (moveEventBuffer_.size() >= 2 &&
               moveEventBuffer_[1].timeUs <= targetTimeUs) {
            moveEventBuffer_.pop_front();
        }

        if (moveEventBuffer_.size() < 2) {
            if (moveEventBuffer_.empty()) {
                return {0.0, 0.0};
            }
            return {moveEventBuffer_.front().posX, moveEventBuffer_.front().posY};
        }

        const MoveEvent& prevEvent = moveEventBuffer_.front();
        const MoveEvent& nextEvent = moveEventBuffer_[1];
        double ratio = static_cast<double>(targetTimeUs - prevEvent.timeUs) /
                       static_cast<double>(nextEvent.timeUs - prevEvent.timeUs);
        double interpPosX = prevEvent.posX + ratio * (nextEvent.posX - prevEvent.posX);
        double interpPosY = prevEvent.posY + ratio * (nextEvent.posY - prevEvent.posY);

        double filteredPosX = filter_.Filter(targetTimeUs, interpPosX);
        double filteredPosY = filter_.Filter(targetTimeUs, interpPosY);
        return {filteredPosX, filteredPosY};
    }

private:
    std::deque<MoveEvent> events_;
    OneEuroFilter filterX_;
    OneEuroFilter filterY_;
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_WINDOW_SCENE_MOVE_RESAMPLER_H
