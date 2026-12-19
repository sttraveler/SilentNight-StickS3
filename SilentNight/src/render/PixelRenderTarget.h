#pragma once
#include <stddef.h>
#include <stdint.h>

namespace render {

class PixelRenderTarget {
public:
    static constexpr uint16_t kMaxW      = 120;
    static constexpr uint16_t kMaxH      = 120;
    static constexpr size_t   kMaxPixels = 68u * 120u; // 8160 px = 16.3 KB

    PixelRenderTarget();

    /**
     * @brief 配置逻辑像素分辨率与整数放大倍率（例如 68x120 scale=2 或 45x80 scale=3）
     */
    bool configure(uint16_t logicalW, uint16_t logicalH, uint8_t scale);

    void clear(uint16_t colorRgb565);
    void putPixel(int32_t x, int32_t y, uint16_t colorRgb565);
    void drawHLine(int32_t x, int32_t y, int32_t w, uint16_t colorRgb565);
    void drawVLine(int32_t x, int32_t y, int32_t h, uint16_t colorRgb565);
    void drawRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t colorRgb565);
    void fillRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t colorRgb565);
    void drawCircle(int32_t cx, int32_t cy, int32_t r, uint16_t colorRgb565);
    void fillCircle(int32_t cx, int32_t cy, int32_t r, uint16_t colorRgb565);

    /**
     * @brief 将低分辨率画布以严格整数倍最近邻方式放大复制到目标帧缓冲（如 135x240 / 240x135）
     */
    void presentNearest(uint16_t* dstBuf, uint16_t dstW, uint16_t dstH) const;

    inline uint16_t  width() const { return width_; }
    inline uint16_t  height() const { return height_; }
    inline uint8_t   scale() const { return scale_; }
    inline uint16_t* buffer() { return buf_; }
    inline const uint16_t* buffer() const { return buf_; }
    inline size_t    usedBytes() const { return static_cast<size_t>(width_) * static_cast<size_t>(height_) * sizeof(uint16_t); }

private:
    uint16_t buf_[kMaxPixels];
    uint16_t width_;
    uint16_t height_;
    uint8_t  scale_;
};

// P1 Foundation 统一画布语义别名
using PixelCanvas = PixelRenderTarget;

} // namespace render
