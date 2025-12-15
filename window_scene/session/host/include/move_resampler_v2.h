#pragma once

#include <cstdint>
#include <deque>
#include <utility>

namespace OHOS::Rosen {

struct MoveEvent {
    int64_t timeUs;
    int32_t posX;
    int32_t posY;
};

class MoveResamplerV2 {
public:
    MoveResamplerV2() = default;

    /** 输入触摸事件 */
    void PushEvent(int64_t timeUs, int32_t posX, int32_t posY);

    /**
     * 重采样接口。
     * nowVsyncUs = 当前 vsync 时间戳（调用方传入）
     * 返回的 MoveEvent posX/posY = 重建出的上一帧 vsync 时刻的触摸位置
     */
    MoveEvent Resample(int64_t nowVsyncUs);

    void Reset();

private:
    void UpdateVsyncTimes(int64_t nowVsyncUs);

    std::pair<double, double> ResampleRaw(int64_t targetTimeUs);

    bool ComputeBucketAverage(int64_t startUs, int64_t endUs,
                            double& outX, double& outY, double& outTimeUs) const;

    void CleanupOldEvents(int64_t latestRelevantTimeUs);

private:
    std::deque<MoveEvent> events_;

    // 自动维护 vsync 时间戳
    int64_t lastVsyncUs_     = 0;   // 当前 vsync
    int64_t prevVsyncUs_     = 0;   // 上一 vsync
    int64_t prevPrevVsyncUs_ = 0;   // 上上一 vsync

    // 自动计算存储窗口大小（一个 vsync 区间 * 2）
    int64_t maxStoreRangeUs_ = 60000; // fallback 默认 2ms，之后自动调整
};

} // namespace OHOS::Rosen
