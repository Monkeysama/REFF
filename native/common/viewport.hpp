#pragma once
#include "protocol.hpp"

namespace reff {
// 一代只对应一个完整尺寸；跨线程读取、发布必须通过 ViewportState，不拆分读取字段。
struct ViewportSnapshot {
    int width = panel_width, height = panel_height;
    std::uint64_t generation = 1;
    Json message() const {
        return {{"type", "viewport"}, {"width", width}, {"height", height}, {"generation", generation}};
    }
};

// 短临界区只覆盖内存快照及非阻塞入队；调用者不得在 send 内重入此状态或等待 IPC。
class ViewportState {
public:
    ViewportSnapshot snapshot() const {
        std::lock_guard lock(mutex_);
        return current_;
    }
    // 重开时即使尺寸相同也要新代次，尺寸来自当前面板，不能复用上次入队的旧值。
    template<class Send> bool update(int width, int height, Send send, bool refresh = false) {
        width = std::clamp(width, 320, frame_max_width);
        height = std::clamp(height, 240, frame_max_height);
        std::lock_guard lock(mutex_);
        if (!refresh && width == current_.width && height == current_.height) return false;
        return publish({width, height, current_.generation + 1}, send);
    }
private:
    template<class Send> bool publish(ViewportSnapshot next, Send send) {
        if (!send(next)) return false;
        current_ = next;
        return true;
    }
    mutable std::mutex mutex_;
    ViewportSnapshot current_;
};
}
