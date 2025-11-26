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

#include <cstdint>
#include <deque>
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
        oss << timeUs << ": [" << posX << ", " << posY << "]";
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

// Recommended One Euro Filter parameters
const FilterParam DEFAULT_FILTER_PARAM = { 0.8, 0.005, 1.0 };

/**
 * One Euro Filter implementation for smoothing input signals.
 */
class OneEuroFilter {
public:
    /**
     * @brief Constructs a OneEuroFilter with specified parameters.
     *
     * @param filterParam Parameters for the filter.
     */
    explicit OneEuroFilter(const FilterParam& filterParam = DEFAULT_FILTER_PARAM) : filterParam_(filterParam) {}

    /**
     * @brief Applies the One Euro Filter to the input value.
     *        The filter adapts its smoothing rate based on the derivative magnitude.
     *
     * @param curTimeUs Current timestamp in microseconds.
     * @param curValue Current input value to be filtered.
     */
    double Filter(int64_t curTimeUs, double curValue);

    /**
     * @brief Resets the filter state.
     */
    void Reset();

private:
    /**
     * @brief Computes the smoothing factor α for a given cutoff frequency.
     */
    double Alpha(double cutoff, double dt) const;

    /**
     * @brief Applies a first-order low-pass filter.
     */
    double Lowpass(double prev, double curr, double alpha) const;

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
    /**
     * @brief Constructs a MoveResampler with specified maximum event interval and filter parameters.
     *
     * @param maxEventIntervalUs Maximum time interval (in microseconds) to keep events in the buffer.
     *                           Defaults to 60ms.
     * @param filterParam Parameters for the One Euro Filter.
     */
    explicit MoveResampler(int64_t maxEventIntervalUs = 60 * 1000,
                           const FilterParam& filterParam = DEFAULT_FILTER_PARAM)
        : maxEventIntervalUs_(maxEventIntervalUs), filterX_(filterParam), filterY_(filterParam) {}

    /**
     * @brief Pushes a new pointer/move event into the buffer.
     *        Old events outside of maxEventIntervalUs_ will be removed.
     *
     * @param timeUs Timestamp of the event in microseconds.
     * @param posX X coordinate of the event.
     * @param posY Y coordinate of the event.
     */
    void PushEvent(int64_t timeUs, int32_t posX, int32_t posY);

    /**
     * @brief Samples the position at the specified target time using interpolation/extrapolation.
     *        The sampled position is further smoothed using the One Euro Filter.
     *
     * @param targetTimeUs The target timestamp to sample at (in microseconds).
     * @return The resampled MoveEvent at the target time.
     */
    MoveEvent SampleAt(int64_t targetTimeUs);

    /**
     * @brief Resets the resampler state, clearing all buffered events and filter states.
     */
    void Reset();

private:
    /**
     * @brief Core sampling logic (no filtering). Produces an interpolated or extrapolated value.
     */
    std::pair<double, double> SampleAtInternal(int64_t targetTimeUs);

    /**
     * @brief Finds the index of the first event with timestamp >= targetTimeUs.
     */
    size_t FindInterpolationSegment(int64_t targetTimeUs) const;

    /**
     * @brief Samples the position at the specified target time using linear interpolation.
     */
    std::pair<double, double> SampleWithLinearInterpolation(int64_t targetTimeUs) const;

    /**
     * @brief Samples the position at the specified target time using linear extrapolation.
     */
    std::pair<double, double> SampleWithLinearExtrapolation(int64_t targetTimeUs) const;

    /**
     * @brief Samples the position at the specified target time using linear fitting.
     */
    std::pair<double, double> SampleWithLinearFitting(int64_t targetTimeUs) const;

    /**
     * @brief Removes outdated events based on the current time window.
     */
    void CleanupOldEvents(int64_t currentTimeUs);

    std::deque<MoveEvent> events_;
    int64_t maxEventIntervalUs_;
    OneEuroFilter filterX_;
    OneEuroFilter filterY_;
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_WINDOW_SCENE_MOVE_RESAMPLER_H
