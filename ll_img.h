#ifndef LL_IMG_H
#define LL_IMG_H

#include <stdint.h>
#include "ll_area.h"

typedef struct {
    uint16_t w;
    uint16_t h;
} ll_img_header_t;

typedef struct {
    ll_img_header_t header;
    uint32_t data_size;
    const uint8_t *data;
} ll_img_dsc_t;

// 绘制图片到 draw buffer
void ll_draw_img(uint8_t *db, int line_bytes, const ll_img_dsc_t *img,
                 int16_t x, int16_t y, const ll_area_t *clip);

#endif
