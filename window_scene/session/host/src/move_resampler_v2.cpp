#include "move_resampler_v2.h"
#include <algorithm>
#include <cmath>

namespace OHOS::Rosen {

void MoveResamplerV2::PushEvent(int64_t timeUs, int32_t posX, int32_t posY)
{
    events_.push_back({ timeUs, posX, posY });
    CleanupOldEvents(timeUs);
}

void MoveResamplerV2::UpdateVsyncTimes(int64_t nowVsyncUs)
{
    // 第一次调用，不完整，初始化 lastVsync
    if (lastVsyncUs_ == 0) {
        lastVsyncUs_ = nowVsyncUs;
        return;
    }

    // 第二次调用，获得 prev/last
    if (prevVsyncUs_ == 0) {
        prevVsyncUs_ = lastVsyncUs_;
        lastVsyncUs_ = nowVsyncUs;
        return;
    }

    // 正常滑动窗口逻辑：
    prevPrevVsyncUs_ = prevVsyncUs_;
    prevVsyncUs_ = lastVsyncUs_;
    lastVsyncUs_ = nowVsyncUs;

    // 推导实际 vsync 间隔（动态）
    const int64_t dt1 = prevVsyncUs_ - prevPrevVsyncUs_;
    const int64_t dt2 = lastVsyncUs_ - prevVsyncUs_;

    if (dt1 > 0 && dt2 > 0) {
        int64_t avg = (dt1 + dt2) / 2;

        // 保留 2 个周期的事件即可
        maxStoreRangeUs_ = std::max<int64_t>(avg * 2, 2000);
    }
}

MoveEvent MoveResamplerV2::Resample(int64_t nowVsyncUs)
{
    // 记录 vsync 时间（内部自动维护 prev/prevPrev）
    UpdateVsyncTimes(nowVsyncUs);

    // vsync 信息不足时，无法重采样，返回最后一个点
    if (prevVsyncUs_ == 0 || prevPrevVsyncUs_ == 0) {
        if (!events_.empty()) {
            const auto& e = events_.back();
            return { e.timeUs, e.posX, e.posY };
        }
        return { nowVsyncUs, 0, 0 };
    }

    // 重采样目标 = 上一帧 vsync
    int64_t targetTimeUs = prevVsyncUs_;

    auto [x, y] = ResampleRaw(targetTimeUs);

    MoveEvent out;
    out.timeUs = targetTimeUs;
    out.posX = static_cast<int32_t>(std::lround(x));
    out.posY = static_cast<int32_t>(std::lround(y));
    return out;
}

std::pair<double, double> MoveResamplerV2::ResampleRaw(int64_t targetTimeUs)
{
    CleanupOldEvents(targetTimeUs);

    // prev bucket (N-1)
    double prevX = 0.0, prevY = 0.0, prevTime = 0.0;
    bool hasPrev = ComputeBucketAverage(
        prevPrevVsyncUs_, prevVsyncUs_,
        prevX, prevY, prevTime);

    // curr bucket (N)
    double currX = 0.0, currY = 0.0, currTime = 0.0;
    bool hasCurr = ComputeBucketAverage(
        prevVsyncUs_, lastVsyncUs_,
        currX, currY, currTime);

    if (hasPrev && hasCurr) {
        // ---------- 正确插值 ----------
        // prevTime ---- targetTimeUs(prevVsyncUs_) ---- currTime
        double denominator = currTime - prevTime;
        if (fabs(denominator) < 1e-6) {
            return { prevX, prevY };
        }
        double ratio = (targetTimeUs - prevTime) / denominator;
        ratio = std::clamp(ratio, 0.0, 1.0);

        double x = prevX + ratio * (currX - prevX);
        double y = prevY + ratio * (currY - prevY);

        return { x, y };
    }

    // Fallback (启动阶段)
    if (hasPrev) return { prevX, prevY };
    if (hasCurr) return { currX, currY };

    if (!events_.empty()) {
        const auto& e = events_.back();
        return { (double)e.posX, (double)e.posY };
    }
    return { 0.0, 0.0 };
}

bool MoveResamplerV2::ComputeBucketAverage(
    int64_t startUs, int64_t endUs,
    double& outX, double& outY, double& outTimeUs) const
{
    double sumX = 0.0, sumY = 0.0, sumT = 0.0;
    int count = 0;

    for (const auto& e : events_) {
        if (e.timeUs >= startUs && e.timeUs < endUs) {
            sumX += e.posX;
            sumY += e.posY;
            sumT += e.timeUs;
            count++;
        }
    }

    if (count == 0) return false;

    outX = sumX / count;
    outY = sumY / count;
    outTimeUs = sumT / count; // **时间中心点（必须）**
    return true;
}

void MoveResamplerV2::CleanupOldEvents(int64_t latestRelevantTimeUs)
{
    // 删除超过 maxStoreRangeUs_ 的过期事件
    int64_t threshold = latestRelevantTimeUs - maxStoreRangeUs_;
    while (!events_.empty() && events_.front().timeUs < threshold) {
        events_.pop_front();
    }
}

void MoveResamplerV2::Reset()
{
    events_.clear();
    lastVsyncUs_ = 0;
    prevVsyncUs_ = 0;
    prevPrevVsyncUs_ = 0;
    maxStoreRangeUs_ = 2000;
}

} // namespace OHOS::Rosen
