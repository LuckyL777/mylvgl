#include "ll_font.h"
#include "ll_color.h"
#include "ll_area.h"
#include <stddef.h>
#include <stdio.h>

/* bpp → opacity 映射表 */
static const uint8_t bpp2_opa[4] = {0, 85, 170, 255};       /* 2bpp */
static const uint8_t bpp4_opa[16] = {                        /* 4bpp */
    0, 17, 34, 51, 68, 85, 102, 119, 136, 153, 170, 187, 204, 221, 238, 255
};

static inline uint8_t get_pixel_opa(const uint8_t *bitmap, uint32_t bit_off, uint8_t bpp)
{
    uint32_t byte_idx = bit_off * bpp / 8;
    uint32_t bit_idx  = (bit_off * bpp) % 8;
    uint8_t val;

    if(bpp == 1) {
        val = (bitmap[byte_idx] >> (7 - bit_idx)) & 0x01;
        return val ? 255 : 0;
    } else if(bpp == 2) {
        val = (bitmap[byte_idx] >> (6 - bit_idx)) & 0x03;
        return bpp2_opa[val];
    } else if(bpp == 4) {
        /* 每字节 2 像素，高 nibble 先 */
        if(bit_off % 2 == 0)
            val = (bitmap[byte_idx] >> 4) & 0x0F;
        else
            val = bitmap[byte_idx] & 0x0F;
        return bpp4_opa[val];
    } else { /* bpp == 8 */
        return bitmap[byte_idx];
    }
}

/* 旧路径：等宽 1bpp 渲染 */
static void draw_label_legacy(uint8_t *fb, int line_bytes, const ll_font_t *font,
                              const char *text, int16_t x, int16_t y,
                              ll_color_t color, const ll_area_t *clip)
{
    ll_area_t clipped = *clip;
    int16_t cur_x = x;
    for(const char *c = text; *c != '\0'; c++) {
        uint16_t char_off = (*c - font->first) * font->char_w * font->char_h / 8;
        for(uint8_t row = 0; row < font->char_h; row++) {
            if(cur_x > clipped.end_x) break;
            if(row + y < clipped.start_y || row + y > clipped.end_y) continue;
            uint8_t char_font = font->bitmap[char_off + row];
            for(uint8_t col = 0; col < font->char_w; col++) {
                if(col + cur_x < clipped.start_x || col + cur_x > clipped.end_x) continue;
                if(char_font & (1 << col)) {
                    *(uint32_t *)(fb + (row + y) * line_bytes + (col + cur_x) * LL_BYTES_PER_PIXEL) = color;
                }
            }
        }
        cur_x += font->char_w;
    }
}

/* 新路径：可变宽度 + 多 bpp 渲染 */
static void draw_label_variable(uint8_t *fb, int line_bytes, const ll_font_t *font,
                                const char *text, int16_t x, int16_t y,
                                ll_color_t color, const ll_area_t *clip)
{
    int16_t cur_x = x;
    int16_t baseline_y = y + font->line_height - font->base_line;
    const char *p = text;


    while(*p) {
        uint8_t bytes;
        uint32_t unicode = ll_utf8_decode(p, &bytes);

        ll_glyph_dsc_t g;
        ll_font_get_glyph_dsc(font, unicode, &g);

        if(g.box_w > 0 && g.box_h > 0) {
            const uint8_t *bmp = ll_font_get_glyph_bitmap(font, unicode);
            if(bmp) {
                int16_t bmp_x = cur_x + g.ofs_x;
                int16_t bmp_y = baseline_y - g.box_h - g.ofs_y;

                for(uint8_t row = 0; row < g.box_h; row++) {
                    int16_t py = bmp_y + row;
                    if(py < clip->start_y || py > clip->end_y) continue;

                    for(uint8_t col = 0; col < g.box_w; col++) {
                        int16_t px = bmp_x + col;
                        if(px < clip->start_x || px > clip->end_x) continue;

                        uint32_t bit_off = row * g.box_w + col;
                        uint8_t opa = get_pixel_opa(bmp, bit_off, font->bpp);
                        if(opa == 0) continue;

                        uint32_t *pixel = (uint32_t *)(fb + py * line_bytes + px * LL_BYTES_PER_PIXEL);
                        if(opa == 255)
                            *pixel = color;
                        else
                            *pixel = ll_color_mix(color, *pixel, opa);
                    }
                }
            }
        }

        cur_x += g.adv_w;
        p += bytes;
    }
}

void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font,
                   const char *text, int16_t x, int16_t y,
                   ll_color_t color, const ll_area_t *clip)
{
    if(font == NULL || text == NULL || clip == NULL) return;

    if(font->glyph_bitmap != NULL)
        draw_label_variable(fb, line_bytes, font, text, x, y, color, clip);
    else
        draw_label_legacy(fb, line_bytes, font, text, x, y, color, clip);
}
