#include "ll_font.h"
#include <stddef.h>

/* UTF-8 解码 */
uint32_t ll_utf8_decode(const char *str, uint8_t *bytes_out)
{
    const uint8_t *s = (const uint8_t *)str;
    if(s[0] < 0x80) {
        *bytes_out = 1;
        return s[0];
    } else if((s[0] & 0xE0) == 0xC0) {
        *bytes_out = 2;
        return ((uint32_t)(s[0] & 0x1F) << 6) | (s[1] & 0x3F);
    } else if((s[0] & 0xF0) == 0xE0) {
        *bytes_out = 3;
        return ((uint32_t)(s[0] & 0x0F) << 12) |
               ((uint32_t)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
    } else if((s[0] & 0xF8) == 0xF0) {
        *bytes_out = 4;
        return ((uint32_t)(s[0] & 0x07) << 18) |
               ((uint32_t)(s[1] & 0x3F) << 12) |
               ((uint32_t)(s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }
    *bytes_out = 1;
    return s[0]; /* fallback */
}

/* 二分查找：在 sorted list 中找 target，返回索引，找不到返回 -1 */
static int sparse_search(const uint16_t *list, uint16_t len, uint16_t target)
{
    int lo = 0, hi = (int)len - 1;
    while(lo <= hi) {
        int mid = (lo + hi) / 2;
        if(list[mid] == target) return mid;
        if(list[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* 从 cmap 查找 glyph_id，返回 glyph_id，找不到返回 0 */
static uint16_t get_glyph_id(const ll_font_t *font, uint32_t unicode)
{
    for(uint16_t i = 0; i < font->cmap_num; i++) {
        const ll_cmap_t *cm = &font->cmaps[i];
        uint32_t rcp = unicode - cm->range_start;
        if(rcp >= cm->range_length) continue;

        switch(cm->data_type) {
        case LL_CMAP_FORMAT0_TINY:
            return cm->glyph_id_start + (uint16_t)rcp;

        case LL_CMAP_FORMAT0_FULL:
            return cm->glyph_id_start + cm->glyph_id_ofs_list[rcp];

        case LL_CMAP_SPARSE_TINY: {
            int idx = sparse_search(cm->unicode_list, cm->list_length, (uint16_t)rcp);
            if(idx >= 0) return cm->glyph_id_start + (uint16_t)idx;
            break;
        }
        case LL_CMAP_SPARSE_FULL: {
            int idx = sparse_search(cm->unicode_list, cm->list_length, (uint16_t)rcp);
            if(idx >= 0) return cm->glyph_id_start + cm->glyph_id_ofs_list[idx];
            break;
        }
        }
    }
    return 0; /* not found */
}

/* 查找 glyph 描述符 */
uint16_t ll_font_get_glyph_dsc(const ll_font_t *font, uint32_t unicode,
                                ll_glyph_dsc_t *out)
{
    if(font == NULL) return 0;

    /* 旧路径：等宽字体 */
    if(font->glyph_bitmap == NULL) {
        if(unicode < font->first || unicode >= font->first + 95) {
            if(out) { out->box_w = 0; out->box_h = 0; out->adv_w = 0; }
            return 0;
        }
        if(out) {
            out->bitmap_index = (unicode - font->first) * font->char_w * font->char_h / 8;
            out->adv_w = font->char_w;
            out->box_w = font->char_w;
            out->box_h = font->char_h;
            out->ofs_x = 0;
            out->ofs_y = 0;
        }
        return font->char_w;
    }

    /* 新路径（glyph_dsc.adv_w 是 8.4 定点数，需要 >>4 转像素） */
    uint16_t gid = get_glyph_id(font, unicode);
    if(gid == 0) {
        if(out) { out->box_w = 0; out->box_h = 0; out->adv_w = 0; }
        return 0;
    }
    if(out) {
        *out = font->glyph_dsc[gid];
        out->adv_w = font->glyph_dsc[gid].adv_w >> 4;
    }
    return font->glyph_dsc[gid].adv_w >> 4;
}

/* 获取 glyph 位图 */
const uint8_t *ll_font_get_glyph_bitmap(const ll_font_t *font, uint32_t unicode)
{
    if(font == NULL) return NULL;

    /* 旧路径 */
    if(font->glyph_bitmap == NULL) {
        if(unicode < font->first || unicode >= font->first + 95) return NULL;
        uint32_t off = (unicode - font->first) * font->char_w * font->char_h / 8;
        return &font->bitmap[off];
    }

    /* 新路径 */
    uint16_t gid = get_glyph_id(font, unicode);
    if(gid == 0) return NULL;
    return &font->glyph_bitmap[font->glyph_dsc[gid].bitmap_index];
}

/* 计算文本像素宽度 */
uint16_t ll_text_get_width(const ll_font_t *font, const char *text)
{
    if(font == NULL || text == NULL) return 0;

    /* 旧路径：等宽 */
    if(font->glyph_bitmap == NULL) {
        uint16_t len = 0;
        for(const char *p = text; *p; p++) len++;
        return len * font->char_w;
    }

    /* 新路径：可变宽度 */
    uint16_t w = 0;
    const char *p = text;
    while(*p) {
        uint8_t bytes;
        uint32_t unicode = ll_utf8_decode(p, &bytes);
        ll_glyph_dsc_t g;
        ll_font_get_glyph_dsc(font, unicode, &g);
        w += g.adv_w;
        p += bytes;
    }
    return w;
}
