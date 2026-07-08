#ifndef LL_COLOR_H
#define LL_COLOR_H

#include <stdint.h>

#define LL_BYTES_PER_PIXEL  4   // 32bpp ARGB8888

typedef uint32_t ll_color_t;

// 规范颜色值：始终用 ARGB8888 定义（A 在 byte3, R 在 byte2, G 在 byte1, B 在 byte0）
#define LL_COLOR_MAKE(r, g, b, a)  ((uint32_t)(a) << 24 | (uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b))

#define LL_COLOR_RED    LL_COLOR_MAKE(255, 0, 0, 255)
#define LL_COLOR_GREEN  LL_COLOR_MAKE(0, 255, 0, 255)
#define LL_COLOR_BLUE   LL_COLOR_MAKE(0, 0, 255, 255)
#define LL_COLOR_YELLOW LL_COLOR_MAKE(255, 255, 0, 255)
#define LL_COLOR_BLACK  LL_COLOR_MAKE(0, 0, 0, 255)
#define LL_COLOR_WHITE  LL_COLOR_MAKE(255, 255, 255, 255)
#define LL_COLOR_GRAY   LL_COLOR_MAKE(128, 128, 128, 255)
#define LL_COLOR_GRAY_HALF   LL_COLOR_MAKE(128, 128, 128, 128)


// ---- framebuffer 像素格式适配 ----
// 在 ll_disp_init 时从 fb_var_screeninfo 读出各通道偏移，存在全局变量里
extern uint8_t ll_fb_r_shift;   // R 通道在 fb 像素中的字节偏移
extern uint8_t ll_fb_g_shift;
extern uint8_t ll_fb_b_shift;
extern uint8_t ll_fb_a_shift;

// 由 ll_disp_init 调用，传入 vinfo 中的各通道偏移（bit 单位）
void ll_color_fmt_init(uint32_t r_off, uint32_t g_off, uint32_t b_off, uint32_t a_off);

// 把规范 ARGB8888 颜色值转为当前 framebuffer 字节序
static inline ll_color_t ll_color_to_fb(ll_color_t c)
{
    uint8_t r = (c >> 16) & 0xFF;
    uint8_t g = (c >> 8) & 0xFF;
    uint8_t b = c & 0xFF;
    uint8_t a = (c >> 24) & 0xFF;
    return ((uint32_t)a << (ll_fb_a_shift * 8))
         | ((uint32_t)r << (ll_fb_r_shift * 8))
         | ((uint32_t)g << (ll_fb_g_shift * 8))
         | ((uint32_t)b << (ll_fb_b_shift * 8));
}


// alpha 混合：fg 按 opa 比例叠加到 bg 上
static inline ll_color_t ll_color_mix(ll_color_t fg, ll_color_t bg, uint8_t opa)
{
    if(opa == 0) return bg;
    if(opa == 255) return fg;
    uint8_t fg_r = (fg >> 16) & 0xFF;
    uint8_t fg_g = (fg >> 8) & 0xFF;
    uint8_t fg_b = fg & 0xFF;
    uint8_t bg_r = (bg >> 16) & 0xFF;
    uint8_t bg_g = (bg >> 8) & 0xFF;
    uint8_t bg_b = bg & 0xFF;
    uint8_t r = ((uint32_t)fg_r * opa + (uint32_t)bg_r * (255 - opa)) >> 8;
    uint8_t g = ((uint32_t)fg_g * opa + (uint32_t)bg_g * (255 - opa)) >> 8;
    uint8_t b = ((uint32_t)fg_b * opa + (uint32_t)bg_b * (255 - opa)) >> 8;
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

#endif
