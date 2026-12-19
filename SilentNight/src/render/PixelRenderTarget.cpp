#include "PixelRenderTarget.h"
#include <string.h>

namespace render {

PixelRenderTarget::PixelRenderTarget()
    : width_(68u),
      height_(120u),
      scale_(2u) {
    memset(buf_, 0, sizeof(buf_));
}

bool PixelRenderTarget::configure(uint16_t logicalW, uint16_t logicalH, uint8_t scale) {
    if (logicalW == 0u || logicalH == 0u || scale == 0u) {
        return false;
    }
    const size_t total = static_cast<size_t>(logicalW) * static_cast<size_t>(logicalH);
    if (total > kMaxPixels) {
        return false;
    }
    width_  = logicalW;
    height_ = logicalH;
    scale_  = scale;
    return true;
}

void PixelRenderTarget::clear(uint16_t colorRgb565) {
    const size_t total = static_cast<size_t>(width_) * static_cast<size_t>(height_);
    if (colorRgb565 == 0u) {
        memset(buf_, 0, total * sizeof(uint16_t));
        return;
    }
    for (size_t i = 0; i < total; ++i) {
        buf_[i] = colorRgb565;
    }
}

void PixelRenderTarget::putPixel(int32_t x, int32_t y, uint16_t colorRgb565) {
    if (x < 0 || y < 0 || x >= static_cast<int32_t>(width_) || y >= static_cast<int32_t>(height_)) {
        return;
    }
    buf_[static_cast<size_t>(y) * static_cast<size_t>(width_) + static_cast<size_t>(x)] = colorRgb565;
}

void PixelRenderTarget::drawHLine(int32_t x, int32_t y, int32_t w, uint16_t colorRgb565) {
    if (w <= 0 || y < 0 || y >= static_cast<int32_t>(height_)) {
        return;
    }
    int32_t x0 = (x < 0) ? 0 : x;
    int32_t x1 = x + w;
    if (x1 > static_cast<int32_t>(width_)) {
        x1 = static_cast<int32_t>(width_);
    }
    if (x0 >= x1) {
        return;
    }
    uint16_t* row = buf_ + static_cast<size_t>(y) * static_cast<size_t>(width_);
    for (int32_t px = x0; px < x1; ++px) {
        row[px] = colorRgb565;
    }
}

void PixelRenderTarget::fillRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t colorRgb565) {
    if (w <= 0 || h <= 0) {
        return;
    }
    int32_t y0 = (y < 0) ? 0 : y;
    int32_t y1 = y + h;
    if (y1 > static_cast<int32_t>(height_)) {
        y1 = static_cast<int32_t>(height_);
    }
    for (int32_t py = y0; py < y1; ++py) {
        drawHLine(x, py, w, colorRgb565);
    }
}

void PixelRenderTarget::drawVLine(int32_t x, int32_t y, int32_t h, uint16_t colorRgb565) {
    if (h <= 0 || x < 0 || x >= static_cast<int32_t>(width_)) {
        return;
    }
    int32_t y0 = (y < 0) ? 0 : y;
    int32_t y1 = y + h;
    if (y1 > static_cast<int32_t>(height_)) {
        y1 = static_cast<int32_t>(height_);
    }
    for (int32_t py = y0; py < y1; ++py) {
        buf_[static_cast<size_t>(py) * static_cast<size_t>(width_) + static_cast<size_t>(x)] = colorRgb565;
    }
}

void PixelRenderTarget::drawRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t colorRgb565) {
    if (w <= 0 || h <= 0) {
        return;
    }
    drawHLine(x, y, w, colorRgb565);
    if (h > 1) {
        drawHLine(x, y + h - 1, w, colorRgb565);
    }
    if (h > 2) {
        drawVLine(x, y + 1, h - 2, colorRgb565);
        if (w > 1) {
            drawVLine(x + w - 1, y + 1, h - 2, colorRgb565);
        }
    }
}

void PixelRenderTarget::drawCircle(int32_t cx, int32_t cy, int32_t r, uint16_t colorRgb565) {
    if (r < 0) return;
    if (r == 0) {
        putPixel(cx, cy, colorRgb565);
        return;
    }
    int32_t x = r;
    int32_t y = 0;
    int32_t err = 1 - x;
    while (x >= y) {
        putPixel(cx + x, cy + y, colorRgb565);
        putPixel(cx + y, cy + x, colorRgb565);
        putPixel(cx - y, cy + x, colorRgb565);
        putPixel(cx - x, cy + y, colorRgb565);
        putPixel(cx - x, cy - y, colorRgb565);
        putPixel(cx - y, cy - x, colorRgb565);
        putPixel(cx + y, cy - x, colorRgb565);
        putPixel(cx + x, cy - y, colorRgb565);
        ++y;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            --x;
            err += 2 * (y - x) + 1;
        }
    }
}

void PixelRenderTarget::fillCircle(int32_t cx, int32_t cy, int32_t r, uint16_t colorRgb565) {
    if (r < 0) return;
    if (r == 0) {
        putPixel(cx, cy, colorRgb565);
        return;
    }
    int32_t x = r;
    int32_t y = 0;
    int32_t err = 1 - x;
    while (x >= y) {
        drawHLine(cx - x, cy + y, 2 * x + 1, colorRgb565);
        drawHLine(cx - x, cy - y, 2 * x + 1, colorRgb565);
        drawHLine(cx - y, cy + x, 2 * y + 1, colorRgb565);
        drawHLine(cx - y, cy - x, 2 * y + 1, colorRgb565);
        ++y;
        if (err < 0) {
            err += 2 * y + 1;
        } else {
            --x;
            err += 2 * (y - x) + 1;
        }
    }
}

void PixelRenderTarget::presentNearest(uint16_t* dstBuf, uint16_t dstW, uint16_t dstH) const {
    if (dstBuf == nullptr || width_ == 0u || height_ == 0u || scale_ == 0u) {
        return;
    }

    const uint16_t s = scale_;
    for (uint16_t sy = 0; sy < height_; ++sy) {
        const uint16_t* srcRow = buf_ + static_cast<size_t>(sy) * static_cast<size_t>(width_);
        const uint16_t dyBase  = static_cast<uint16_t>(sy * s);
        if (dyBase >= dstH) {
            break;
        }

        // 先展开写入首行，再 memcpy 复制到同组其余 (s - 1) 行，极速最近邻放大
        uint16_t* firstDstRow = dstBuf + static_cast<size_t>(dyBase) * static_cast<size_t>(dstW);
        uint16_t dx = 0u;
        if (s == 2u) {
            for (uint16_t sx = 0; sx < width_ && dx < dstW; ++sx) {
                const uint16_t col = srcRow[sx];
                firstDstRow[dx++] = col;
                if (dx < dstW) {
                    firstDstRow[dx++] = col;
                }
            }
        } else if (s == 3u) {
            for (uint16_t sx = 0; sx < width_ && dx < dstW; ++sx) {
                const uint16_t col = srcRow[sx];
                firstDstRow[dx++] = col;
                if (dx < dstW) firstDstRow[dx++] = col;
                if (dx < dstW) firstDstRow[dx++] = col;
            }
        } else {
            for (uint16_t sx = 0; sx < width_ && dx < dstW; ++sx) {
                const uint16_t col = srcRow[sx];
                for (uint16_t k = 0; k < s && dx < dstW; ++k) {
                    firstDstRow[dx++] = col;
                }
            }
        }

        const size_t rowBytes = static_cast<size_t>(dstW) * sizeof(uint16_t);
        for (uint16_t ry = 1u; ry < s; ++ry) {
            const uint16_t dy = static_cast<uint16_t>(dyBase + ry);
            if (dy >= dstH) {
                break;
            }
            memcpy(dstBuf + static_cast<size_t>(dy) * static_cast<size_t>(dstW), firstDstRow, rowBytes);
        }
    }
}


} // namespace render
