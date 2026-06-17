#include"ll_font.h"
#include"ll_color.h"
#include"ll_area.h"



void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font, const char *text, uint16_t x, uint16_t y, ll_color_t color, const ll_area_t *clip)
{
    ll_area_t clipped = *clip;
    uint16_t cur_x = x;
    for(const char *c = text; *c != '\0'; c++)
    {
        uint16_t char_off = (*c - font->first)*font->char_w*font->char_h/8;
        for(uint8_t row = 0; row < font->char_h; row++)
        {
            if(cur_x > clipped.end_x) break;
            if(row + y < clipped.start_y || row + y > clipped.end_y) continue;
            uint8_t char_font = font->bitmap[char_off + row];
            for(uint8_t col = 0; col < font->char_w; col++)
            {
                if(col + cur_x < clipped.start_x || col +  cur_x > clipped.end_x) continue;
                if(char_font & (1 << col))
                {
                    *(uint32_t *)(fb + (row + y) * line_bytes + (col + cur_x) * LL_BYTES_PER_PIXEL) = color;
                }
            }
        }
        cur_x += font->char_w;
    }
}


// void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font, const char *text, uint16_t x, uint16_t y, ll_color_t color, const ll_area_t *clip)
// {
//     ll_area_t clipped = *clip;
//     uint16_t cur_x = x;
//     for(const char *c = text; *c != '\0'; c++)
//     {
//         uint16_t char_off = (*c - font->first)*font->char_w*font->char_h/8;
//         for(uint8_t row = 0; row < font->char_h; row++)
//         {
//             if(cur_x > clipped.end_x) break;
//             if(row + y < clipped.start_y || row + y > clipped.end_y) continue;
//             uint8_t char_font = font->bitmap[char_off + row];
//             for(uint8_t col = 0; col < font->char_w; col++)
//             {
//                 if(col + cur_x < clipped.start_x || col +  cur_x > clipped.end_x) continue;
//                 if(char_font & (1 << col))
//                 {
//                     *(uint32_t *)(fb + (row + y) * line_bytes + (col + cur_x) * LL_BYTES_PER_PIXEL) = color;
//                 }
//             }
//         }
//         cur_x += font->char_w;
//     }
// }

