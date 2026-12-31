#include "WinFrameGeom.h"

namespace vtframe {

namespace {

int maxInt(int a, int b) { return a > b ? a : b; }

int minInt(int a, int b) { return a < b ? a : b; }

}  // namespace

MaxInfo maxInfoFor(const Rect& monitor, const Rect& work) {
    MaxInfo m;
    m.x = work.x - monitor.x;
    m.y = work.y - monitor.y;
    m.w = work.w;
    m.h = work.h;
    return m;
}

Rect clampToWork(const Rect& proposed, const Rect& work) {
    Rect r;
    const int left = maxInt(proposed.x, work.x);
    const int top = maxInt(proposed.y, work.y);
    int right = minInt(proposed.x + proposed.w, work.x + work.w);
    int bottom = minInt(proposed.y + proposed.h, work.y + work.h);
    right = maxInt(right, left);
    bottom = maxInt(bottom, top);
    r.x = left;
    r.y = top;
    r.w = right - left;
    r.h = bottom - top;
    return r;
}

int resizeBorder(int dpi) {
    const int d = dpi > 0 ? dpi : 96;
    const int px = (10 * d + 48) / 96;
    return px < 8 ? 8 : px;
}

Hit frameHitTest(int x, int y, int w, int h, int border, bool maximized) {
    if (maximized || border <= 0) {
        return Hit::Client;
    }
    if (x < 0 || y < 0 || x >= w || y >= h) {
        return Hit::Client;
    }
    const bool left = x < border;
    const bool right = x >= w - border;
    const bool top = y < border;
    const bool bottom = y >= h - border;
    if (left && top) {
        return Hit::TopLeft;
    }
    if (right && top) {
        return Hit::TopRight;
    }
    if (left && bottom) {
        return Hit::BottomLeft;
    }
    if (right && bottom) {
        return Hit::BottomRight;
    }
    if (left) {
        return Hit::Left;
    }
    if (right) {
        return Hit::Right;
    }
    if (top) {
        return Hit::Top;
    }
    if (bottom) {
        return Hit::Bottom;
    }
    return Hit::Client;
}

Hit resolveFrameHit(bool interactive, bool caption, bool edgeExempt, int x,
                    int y, int w, int h, int border, bool maximized) {
    const Hit edge = edgeExempt ? Hit::Client
                                : frameHitTest(x, y, w, h, border, maximized);
    if (edge != Hit::Client) {
        return edge;
    }
    if (interactive || edgeExempt) {
        return Hit::Client;
    }
    return caption ? Hit::Caption : Hit::Client;
}

}  // namespace vtframe
