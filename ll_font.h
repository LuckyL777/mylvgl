#ifndef LL_FONT_H
#define LL_FONT_H

#include <stdint.h>


typedef struct {
    const uint8_t *bitmap;   // 字形位图数据首地址
    uint8_t       char_w;    // 单字宽，等宽字体固定
    uint8_t       char_h;    // 单字高
    uint8_t       first;     // 起始字符，通常是空格 (0x20)
} ll_font_t;

  extern const uint8_t  ll_font_8x16_data[];   // 位图数据在 .c 里
  extern const ll_font_t ll_font_builtin;       // 字体描述符在 .c 里

#endif