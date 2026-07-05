#ifndef LL_DRAW_BUF_H                                                    
#define LL_DRAW_BUF_H                                                    
                                                                                
#include <stdint.h>                                                      
#include <stdlib.h>                                                      
#include <string.h> 

typedef struct ll_draw_buf{
    uint8_t *buf;
    uint16_t width;
    uint16_t height;
    int line_bytes;
    int bpp_bytes;
} ll_draw_buf_t;

static inline void ll_draw_buf_init(ll_draw_buf_t *draw_buf, uint16_t width, uint16_t height, int bpp_bytes)
{
    draw_buf->buf = (uint8_t *)malloc(width * height * bpp_bytes);
    if(draw_buf->buf == NULL) return;
    draw_buf->width = width;
    draw_buf->height = height;
    draw_buf->line_bytes = width * bpp_bytes;
    draw_buf->bpp_bytes = bpp_bytes;
    memset(draw_buf->buf,0,width * height * bpp_bytes);
}

static inline uint8_t *ll_draw_buf_get_row(ll_draw_buf_t *draw_buf, uint16_t y)
{
    return draw_buf->buf + y * draw_buf->line_bytes;
}

static inline void ll_draw_buf_deinit(ll_draw_buf_t *draw_buf)
{
    if(draw_buf->buf == NULL) return;
    free(draw_buf->buf);
    draw_buf->buf = NULL;
}


#endif