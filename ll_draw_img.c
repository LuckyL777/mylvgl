#include "ll_img.h"
#include "ll_area.h"
#include "ll_color.h"
#include <stdlib.h>

void ll_draw_img(uint8_t *db, int line_bytes, const ll_img_dsc_t *img,
                 int16_t x, int16_t y, const ll_area_t *clip)
{
    if(db == NULL || img == NULL || img->data == NULL) return;

    // 图片区域
    ll_area_t img_area;
    img_area.start_x = x;
    img_area.start_y = y;
    img_area.end_x = x + img->header.w - 1;
    img_area.end_y = y + img->header.h - 1;

    // 计算裁剪区域
    ll_area_t clipped;
    if(!ll_area_intersect_safe(&clipped, &img_area, clip)) return;

    const uint32_t *pixels = (const uint32_t *)img->data;

    for(uint16_t cy = clipped.start_y; cy <= clipped.end_y; cy++) {
        for(uint16_t cx = clipped.start_x; cx <= clipped.end_x; cx++) {
            // 图片内坐标
            uint16_t ix = cx - x;
            uint16_t iy = cy - y;

            uint32_t pixel = pixels[iy * img->header.w + ix];
            uint8_t a = (pixel >> 24) & 0xFF;

            if(a == 0) continue;  // 完全透明，跳过

            uint32_t *dst = (uint32_t *)(db + cy * line_bytes + cx * LL_BYTES_PER_PIXEL);

            if(a == 255) {
                *dst = pixel;
            } else {
                // alpha 混合
                uint8_t sr = (pixel >> 16) & 0xFF;
                uint8_t sg = (pixel >> 8) & 0xFF;
                uint8_t sb = pixel & 0xFF;

                uint32_t bg = *dst;
                uint8_t br = (bg >> 16) & 0xFF;
                uint8_t bg_g = (bg >> 8) & 0xFF;
                uint8_t bb = bg & 0xFF;

                uint8_t r = ((uint32_t)sr * a + (uint32_t)br * (255 - a)) / 255;
                uint8_t g = ((uint32_t)sg * a + (uint32_t)bg_g * (255 - a)) / 255;
                uint8_t b = ((uint32_t)sb * a + (uint32_t)bb * (255 - a)) / 255;

                *dst = 0xFF000000 | (r << 16) | (g << 8) | b;
            }
        }
    }
}
