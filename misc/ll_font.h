#ifndef LL_FONT_H
#define LL_FONT_H

#include <stdint.h>

/* cmap data_type */
#define LL_CMAP_FORMAT0_TINY    0
#define LL_CMAP_FORMAT0_FULL    1
#define LL_CMAP_SPARSE_TINY     2
#define LL_CMAP_SPARSE_FULL     3

/* glyph 描述符（对应 lv_font_conv 生成的数据） */
typedef struct {
    uint32_t bitmap_index;   /* 在 glyph_bitmap[] 中的字节偏移 */
    uint16_t adv_w;          /* 前进宽度，像素 */
    uint8_t  box_w;          /* 位图宽 */
    uint8_t  box_h;          /* 位图高 */
    int8_t   ofs_x;          /* x 偏移（笔触到位图左边缘） */
    int8_t   ofs_y;          /* y 偏移（从行顶算，正值=向下） */
} ll_glyph_dsc_t;

/* cmap：Unicode → glyph_id 映射 */
typedef struct {
    uint32_t range_start;
    uint16_t range_length;
    uint16_t glyph_id_start;
    const uint16_t *unicode_list;       /* SPARSE: 码点表（相对 range_start） */
    const uint16_t *glyph_id_ofs_list;  /* FULL: 偏移表 */
    uint16_t list_length;
    uint8_t  data_type;                 /* LL_CMAP_FORMAT0_* / LL_CMAP_SPARSE_* */
} ll_cmap_t;

/* 字体描述符 */
typedef struct {
    /* 新路径：可变宽度 + 多 bpp */
    const uint8_t *glyph_bitmap;           /* 所有 glyph 位图的平坦数组 */
    const ll_glyph_dsc_t *glyph_dsc;       /* glyph 描述符表 */
    const ll_cmap_t *cmaps;                /* cmap 映射表 */
    uint16_t cmap_num;                     /* cmap 条目数 */
    uint16_t line_height;                  /* 行高，像素 */
    uint16_t base_line;                    /* 基线距行底的距离 */
    uint8_t  bpp;                          /* 每像素位数：1, 2, 4, 8 */

    /* 旧路径：等宽 1bpp（glyph_bitmap == NULL 时使用） */
    const uint8_t *bitmap;
    uint8_t  char_w;
    uint8_t  char_h;
    uint8_t  first;
} ll_font_t;

/* 字体查找 API */
uint16_t ll_font_get_glyph_dsc(const ll_font_t *font, uint32_t unicode,
                                ll_glyph_dsc_t *out);
const uint8_t *ll_font_get_glyph_bitmap(const ll_font_t *font, uint32_t unicode);
uint16_t ll_text_get_width(const ll_font_t *font, const char *text);

/* UTF-8 解码：返回字符的 Unicode 码点，*bytes_out 写入消耗的字节数 */
uint32_t ll_utf8_decode(const char *str, uint8_t *bytes_out);

/* 内建字体 */
extern const uint8_t  ll_font_8x16_data[];
extern const ll_font_t ll_font_builtin;

#endif
