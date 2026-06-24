#include"ll_area.h"
#include"ll_color.h"
#include"ll_mask_circle.h"
#include"ll_style.h"
#include <stdint.h>

void ll_draw_rect_border(uint8_t *db, int line_bytes, const ll_area_t *area, 
                          ll_color_t color, uint8_t opa, uint8_t width, uint8_t side,
                          const ll_area_t *clip);

ll_color_t ll_color_mix(ll_color_t fg, ll_color_t bg, uint8_t opa)
{
    if(opa == 0) return bg;
    if(opa == 255) return fg;
    uint8_t fg_r = (fg >> 16) & 0xFF;
    uint8_t fg_g = (fg >> 8) & 0xFF;
    uint8_t fg_b = fg & 0xFF;
    uint8_t bg_r = (bg >> 16) & 0xFF;
    uint8_t bg_g = (bg >> 8) & 0xFF;
    uint8_t bg_b = bg & 0xFF;
    uint8_t r = ((uint32_t)fg_r * opa  + (uint32_t)bg_r * (255 - opa)) / 255;
    uint8_t g = ((uint32_t)fg_g * opa  + (uint32_t)bg_g * (255 - opa)) / 255;
    uint8_t b = ((uint32_t)fg_b * opa  + (uint32_t)bg_b * (255 - opa)) / 255;
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

void ll_draw_rect_fill(uint8_t *db, int line_bytes,const ll_area_t *area, ll_color_t color, uint8_t opa, const ll_area_t *clip)
{
    ll_area_t clipped;
    if(!ll_area_intersect_safe(&clipped, area, clip)) return;
    if(opa == 255) {
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        for (int16_t x = clipped.start_x; x <= clipped.end_x; x++)
        {
            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
        }
    }
    }else{
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        for (int16_t x = clipped.start_x; x <= clipped.end_x; x++)
        {
            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
            pixel = ll_color_mix(color, pixel, opa);
            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
        }
    }
    }

}

static inline bool ll_point_in_radius(int px, int py, int cx, int cy, int radius)
{
    return (px - cx) * (px - cx) + (py - cy) * (py - cy) <= radius * radius;
}


void ll_draw_fill_radius_no(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip)
{
    ll_area_t clipped;
    if(!ll_area_intersect_safe(&clipped, area, clip)) return;
    if(radius <= 0) {ll_draw_rect_fill(db, line_bytes, area, color, opa, clip);return;};
    int max_radius = (area->end_x - area->start_x) / 2;
    if(radius > max_radius) radius = max_radius;
    max_radius = (area->end_y - area->start_y) / 2;
    if(radius > max_radius) radius = max_radius;
    
    int16_t cx_ul = area->start_x + radius;
    int16_t cy_ul = area->start_y + radius;
    int16_t cx_ur = area->end_x - radius;
    int16_t cy_ur = area->start_y + radius;
    int16_t cx_ll = area->start_x + radius;
    int16_t cy_ll = area->end_y - radius;
    int16_t cx_lr = area->end_x - radius;
    int16_t cy_lr = area->end_y - radius;

     int16_t mid_x1 = cx_ul;
     int16_t mid_y1 = cy_ul;
     int16_t mid_x2 = cx_ur;
     int16_t mid_y2 = cy_ur;

    if(opa == 255) {
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {

        for (int16_t x = clipped.start_x; x <= clipped.end_x; x++)
        {
            bool draw = false;
            if(x < cx_ul && y < cy_ul)        //左上角
            {
                if(ll_point_in_radius(x, y, cx_ul, cy_ul, radius))
                    draw = true;
            }else if (x > cx_ur && y < cy_ur) //右上角
            {
                if(ll_point_in_radius(x, y, cx_ur, cy_ur, radius))
                    draw = true;
            }else if(x < cx_ll && y > cy_ll)  //左下角
            {
                if(ll_point_in_radius(x, y, cx_ll, cy_ll, radius))
                    draw = true;
            }else if(x > cx_lr && y > cy_lr)  //右下角
            {
                if(ll_point_in_radius(x, y, cx_lr, cy_lr, radius))
                    draw = true;
            }else{
                draw = true;
            }
            if(draw) {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }
        }
    }
    }else{
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        for (int16_t x = clipped.start_x; x <= clipped.end_x; x++)
        {
            bool draw = false;
            if(x < cx_ul && y < cy_ul)        //左上角
            {
                if(ll_point_in_radius(x, y, cx_ul, cy_ul, radius))
                    draw = true;
            }else if (x > cx_ur && y < cy_ur) //右上角
            {
                if(ll_point_in_radius(x, y, cx_ur, cy_ur, radius))
                    draw = true;
            }else if(x < cx_ll && y > cy_ll)  //左下角
            {
                if(ll_point_in_radius(x, y, cx_ll, cy_ll, radius))
                    draw = true;
            }else if(x > cx_lr && y > cy_lr)  //右下角
            {
                if(ll_point_in_radius(x, y, cx_lr, cy_lr, radius))      
                    draw = true;
            }else{
                draw = true;
            }
            if(draw) {
                uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                pixel = ll_color_mix(color, pixel, opa);
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }
        }
    }
    }
}



void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip)
{
    ll_area_t clipped;
    if(!ll_area_intersect_safe(&clipped, area, clip)) return;
    if(radius <= 0) {ll_draw_rect_fill(db, line_bytes, area, color, opa, clip);return;};
    int max_radius = (area->end_x - area->start_x) / 2;
    if(radius > max_radius) radius = max_radius;
    max_radius = (area->end_y - area->start_y) / 2;
    if(radius > max_radius) radius = max_radius;

    int16_t cx_ul = area->start_x + radius;
    int16_t cy_ul = area->start_y + radius;
    int16_t cx_ur = area->end_x - radius;
    int16_t cy_ur = area->start_y + radius;
    int16_t cx_ll = area->start_x + radius;
    int16_t cy_ll = area->end_y - radius;
    int16_t cx_lr = area->end_x - radius;
    int16_t cy_lr = area->end_y - radius;

    int16_t mid_x1 = cx_ul;
    int16_t mid_y1 = cy_ul;
    int16_t mid_x2 = cx_ll;
    int16_t mid_y2 = cy_ll;

    int16_t mid_xul = cx_ul > clipped.start_x ? cx_ul : clipped.start_x;
    int16_t mid_xur = cx_ur < clipped.end_x ? cx_ur : clipped.end_x;
    int16_t mid_xll = cx_ll > clipped.start_x ? cx_ll : clipped.start_x;
    int16_t mid_xlr = cx_lr < clipped.end_x ? cx_lr : clipped.end_x;

    const ll_circle_t *ll_circle;
    ll_circle = ll_circle_get(radius);


    if(opa == 255) {
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        if(y <= mid_y1)
        {
            int16_t y_off = radius - (y - area->start_y);
            if(y_off > radius) continue;
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
            
            for(int16_t x = mid_xul; x <= mid_xur; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else if(y >= mid_y2){
            int16_t y_off = radius - (area->end_y - y);
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            for(int16_t x = mid_xll; x <= mid_xlr; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else{
            for(int16_t x = clipped.start_x; x <= clipped.end_x; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }
        }
    }
    }else{
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        if(y <= mid_y1)
        {
            int16_t y_off = radius - (y - area->start_y);
            if(y_off > radius) continue;
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            for(int16_t x = cx_ul; x <= cx_ur; x++)
            {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else if(y >= mid_y2){
            int16_t y_off = radius - (area->end_y - y);
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            for(int16_t x = cx_ul; x <= cx_ur; x++)
            {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else{
            for(int16_t x = clipped.start_x; x <= clipped.end_x; x++)
            {
                uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                pixel = ll_color_mix(color, pixel, opa);
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }
        }
    }
    }
}


void ll_draw_rect_border_bottom(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint8_t radius, uint8_t width, const ll_area_t *clip)
{
    radius += width;
    ll_area_t clipped;
    if(!ll_area_intersect_safe(&clipped, area, clip)) return;
    if(radius <= 0) {ll_draw_rect_fill(db, line_bytes, area, color, opa, clip);return;};
    int max_radius = (area->end_x - area->start_x) / 2;
    if(radius > max_radius) radius = max_radius;
    max_radius = (area->end_y - area->start_y) / 2;
    if(radius > max_radius) radius = max_radius;
    
    int16_t cx_ul = area->start_x + radius ;
    int16_t cy_ul = area->start_y + radius ;
    int16_t cx_ur = area->end_x - radius ;
    int16_t cy_ur = area->start_y + radius ;
    int16_t cx_ll = area->start_x + radius ;
    int16_t cy_ll = area->end_y - radius ;
    int16_t cx_lr = area->end_x - radius ;
    int16_t cy_lr = area->end_y - radius ;

    int16_t mid_x1 = cx_ul;
    int16_t mid_y1 = cy_ul;
    int16_t mid_x2 = cx_ll;
    int16_t mid_y2 = cy_ll;

    const ll_circle_t *ll_circle;
    ll_circle = ll_circle_get(radius);

    
    if(opa == 255) {
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        if(y <= mid_y1)
        {
            int16_t y_off = radius - (y - area->start_y);
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            if(y < area->start_y + width)
            {
                for(int16_t x = cx_ul; x <= cx_ur; x++)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else if(y >= mid_y2){
            int16_t y_off = radius - (area->end_y - y);
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            if(y > area->end_y - width)
            {
                for(int16_t x = cx_ul; x <= cx_ur; x++)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else{
            int16_t start_x_left = clipped.start_x;
            int16_t end_x_left = start_x_left + width;
            int16_t end_x_right = clipped.end_x;
            int16_t start_x_right = end_x_right - width;
            for(int16_t x = start_x_left; x <= end_x_left; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }
            for(int16_t x = start_x_right; x <= end_x_right; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }
        }
    }
    }else{
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        if(y <= mid_y1)
        {
            int16_t y_off = radius - (y - area->start_y);
            if(y_off > radius) continue;
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            if(y < area->start_y + width)
            {
                for(int16_t x = cx_ul; x <= cx_ur; x++)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else if(y >= mid_y2){
            int16_t y_off = radius - (area->end_y - y);
            int16_t x_start = ll_circle->x_start[y_off];
            uint8_t opa_edge = ll_circle->opa[y_off];
            int16_t x_edge_left = cx_ul - x_start;
            for (int16_t x = clipped.start_x; x < cx_ul; x++)
            {
                if(x > x_edge_left)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_left){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }

            if(y > area->end_y - width)
            {
                for(int16_t x = cx_ul; x <= cx_ur; x++)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }
            }

            int16_t x_edge_right = cx_ur + x_start;
            for (int16_t x = cx_ur; x <= clipped.end_x; x++)
            {
                if(x < x_edge_right)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else if(x == x_edge_right){
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa_edge);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }else{
                    continue;
                }
            }
        }else{
            int16_t start_x_left = clipped.start_x;
            int16_t end_x_left = start_x_left + width;
            int16_t end_x_right = clipped.end_x;
            int16_t start_x_right = end_x_right - width;
            for(int16_t x = start_x_left; x <= end_x_left; x++)
            {
                uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                pixel = ll_color_mix(color, pixel, opa);
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }
            for(int16_t x = start_x_right; x <= end_x_right; x++)
            {
                uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                pixel = ll_color_mix(color, pixel, opa);
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }
        }
    }
    }
}


void ll_draw_rect_border_full(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint8_t radius, uint8_t width, const ll_area_t *clip)
{

    if(width <= 0) return;
    if(radius <= 0) {
        ll_draw_rect_border(db, line_bytes, area, color, opa, width, LL_BORDER_SIDE_FULL, clip);
        return;
    }
    ll_area_t clipped;
    if(!ll_area_intersect_safe(&clipped, area, clip)) return;
    int max_radius = (area->end_x - area->start_x) / 2;
    if(radius > max_radius) radius = max_radius;
    max_radius = (area->end_y - area->start_y) / 2;
    if(radius > max_radius) radius = max_radius;
    
    int16_t cx_ul = area->start_x + radius ;
    int16_t cy_ul = area->start_y + radius ;
    int16_t cx_ur = area->end_x - radius ;
    int16_t cy_ur = area->start_y + radius ;
    int16_t cx_ll = area->start_x + radius ;
    int16_t cy_ll = area->end_y - radius ;
    int16_t cx_lr = area->end_x - radius ;
    int16_t cy_lr = area->end_y - radius ;

    int16_t mid_x1 = cx_ul;
    int16_t mid_y1 = cy_ul;
    int16_t mid_x2 = cx_ll;
    int16_t mid_y2 = cy_ll;

    int16_t mid_xul = cx_ul > clipped.start_x ? cx_ul : clipped.start_x;
    int16_t mid_xur = cx_ur < clipped.end_x ? cx_ur : clipped.end_x;
    int16_t mid_xll = cx_ll > clipped.start_x ? cx_ll : clipped.start_x;
    int16_t mid_xlr = cx_lr < clipped.end_x ? cx_lr : clipped.end_x;

    const ll_circle_t *ll_circle;
    ll_circle = ll_circle_get(radius);

    uint8_t radius_inner = (radius - width) > 1 ? radius - width : 1;
    const ll_circle_t *ll_circle_inner;
    ll_circle_inner = ll_circle_get(radius_inner);
    
    int16_t y_off;
    int16_t y_off_inner;
    int16_t x_start;
    uint8_t opa_edge;
    int16_t x_edge_left;
    int16_t x_start_inner;
    uint8_t opa_edge_inner;
    int16_t x_edge_left_inner;
    int16_t x_edge_right;
    int16_t x_edge_right_inner;

    int16_t mid_x_start_left = area->start_x > clipped.start_x ? area->start_x : clipped.start_x;
    int16_t mid_x_end_left = area->start_x + width < clipped.end_x ? area->start_x + width : clipped.end_x + 1;
    int16_t mid_x_start_right = area->end_x - width > clipped.start_x ? area->end_x - width : clipped.start_x - 1;
    int16_t mid_x_end_right = area->end_x < clipped.end_x ? area->end_x : clipped.end_x;

    if(opa == 255) {
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        if(y <= mid_y1)
        {
            y_off = radius - (y - area->start_y);
            x_start = ll_circle->x_start[y_off];
            opa_edge = ll_circle->opa[y_off];
            x_edge_left = cx_ul - x_start;

            y_off_inner = radius_inner - (y - area->start_y - width);
            x_start_inner = ll_circle_inner->x_start[y_off_inner];
            opa_edge_inner = ll_circle_inner->opa[y_off_inner];
            x_edge_left_inner = cx_ul - x_start_inner;
            if(y < area->start_y + width)
            {
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {

                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;

                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        if(x < x_edge_left_inner)
                        {
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                        }else if(x == x_edge_left_inner){
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                            // uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            // pixel = ll_color_mix(color, pixel, opa_edge_inner);
                            // *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }

            if(y < area->start_y + width)
            {
                for(int16_t x = mid_xul; x <= mid_xur; x++)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }
            }

            x_edge_right = cx_ur + x_start;
            x_edge_right_inner = cx_ur + x_start_inner;
            if(y < area->start_y + width)
            {
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        if(x > x_edge_right_inner)
                        {
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                        }else if(x == x_edge_right_inner){
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }

            }
        }else if(y >= mid_y2){
            y_off = radius - (area->end_y - y);
            x_start = ll_circle->x_start[y_off];
            opa_edge = ll_circle->opa[y_off];
            x_edge_left = cx_ul - x_start;

            y_off_inner = y - cy_ll;
            x_start_inner = ll_circle_inner->x_start[y_off_inner];
            opa_edge_inner = ll_circle_inner->opa[y_off_inner];
            x_edge_left_inner = cx_ul - x_start_inner;

            if(y > area->end_y - width)
            {
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        if(x < x_edge_left_inner)
                        {
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                        }else if(x == x_edge_left_inner){
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }

            }

            if(y > area->end_y - width)
            {
                for(int16_t x = mid_xll; x <= mid_xlr; x++)
                {
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                }
            }

            int16_t x_edge_right = cx_ur + x_start;
            int16_t x_edge_right_inner = cx_ur + x_start_inner;
            if(y > area->end_y - width)
            {
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        if(x > x_edge_right_inner)
                        {
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                        }else if(x == x_edge_right_inner){
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }
        }else{
            for(int16_t x = mid_x_start_left; x < mid_x_end_left; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }
            for(int16_t x = mid_x_start_right + 1; x <= mid_x_end_right; x++)
            {
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = color;
            }
        }
    }
    }else{
    for (int16_t y = clipped.start_y; y <= clipped.end_y; y++)
    {
        if(y <= mid_y1)
        {
            y_off = radius - (y - area->start_y);
            if(y_off > radius) continue;
            x_start = ll_circle->x_start[y_off];
            opa_edge = ll_circle->opa[y_off];
            x_edge_left = cx_ul - x_start;

            y_off_inner = radius_inner - (y - area->start_y - width);
            x_start_inner = ll_circle_inner->x_start[y_off_inner];
            opa_edge_inner = ll_circle_inner->opa[y_off_inner];
            x_edge_left_inner = cx_ul - x_start_inner;
            if(y < area->start_y + width)
            {
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        if(x < x_edge_left_inner)
                        {
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else if(x == x_edge_left_inner){
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }

            if(y < area->start_y + width)
            {
                for(int16_t x = mid_xul; x <= mid_xur; x++)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }
            }

            x_edge_right = cx_ur + x_start;
            x_edge_right_inner = cx_ur + x_start_inner;
            if(y < area->start_y + width)
            {
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        if(x > x_edge_right_inner)
                        {
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else if(x == x_edge_right_inner){
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }
        }else if(y >= mid_y2){
            y_off = radius - (area->end_y - y);
            x_start = ll_circle->x_start[y_off];
            opa_edge = ll_circle->opa[y_off];
            x_edge_left = cx_ul - x_start;

            y_off_inner = y - mid_y2;
            x_start_inner = ll_circle_inner->x_start[y_off_inner];
            opa_edge_inner = ll_circle_inner->opa[y_off_inner];
            x_edge_left_inner = cx_ul - x_start_inner;

            if(y > area->end_y - width)
            {
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = clipped.start_x; x < cx_ul; x++)
                {
                    if(x > x_edge_left)
                    {
                        if(x < x_edge_left_inner)
                        {
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else if(x == x_edge_left_inner){
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_left){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }

            }

            if(y > area->end_y - width)
            {
                for(int16_t x = mid_xll; x <= mid_xlr; x++)
                {
                    uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                    pixel = ll_color_mix(color, pixel, opa);
                    *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                }
            }

            x_edge_right = cx_ur + x_start;
            x_edge_right_inner = cx_ur + x_start_inner;
            if(y > area->end_y - width)
            {
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }else{
                for (int16_t x = cx_ur; x <= clipped.end_x; x++)
                {
                    if(x < x_edge_right)
                    {
                        if(x > x_edge_right_inner)
                        {
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else if(x == x_edge_right_inner){
                            uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                            pixel = ll_color_mix(color, pixel, opa);
                            *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                        }else{
                            continue;
                        }
                    }else if(x == x_edge_right){
                        uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                        pixel = ll_color_mix(color, pixel, opa_edge);
                        *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
                    }else{
                        continue;
                    }
                }
            }
        }else{
            for(int16_t x = mid_x_start_left; x < mid_x_end_left; x++)
            {
                uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                pixel = ll_color_mix(color, pixel, opa);
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }
            for(int16_t x = mid_x_start_right + 1; x <= mid_x_end_right; x++)
            {
                uint32_t pixel = *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL);
                pixel = ll_color_mix(color, pixel, opa);
                *(uint32_t *)(db + y * line_bytes + x * LL_BYTES_PER_PIXEL) = pixel;
            }
        }
    }
    }
}




void ll_draw_rect_border(uint8_t *db, int line_bytes, const ll_area_t *area, 
                          ll_color_t color, uint8_t opa, uint8_t width, uint8_t side,
                          const ll_area_t *clip)
{
    if(width == 0 || side == LL_BORDER_SIDE_NONE) return;
    ll_area_t a;
    int16_t sx = area->start_x, sy = area->start_y;
    int16_t ex = area->end_x, ey = area->end_y;
    // 左右边的 y 范围：避开已画的上下边
    int16_t inner_y1 = sy + ((side & LL_BORDER_SIDE_TOP) ? width : 0);
    int16_t inner_y2 = ey - ((side & LL_BORDER_SIDE_BOTTOM) ? width : 0);

    if(side & LL_BORDER_SIDE_TOP) {
        ll_area_set(&a, sx, sy, ex, sy + width - 1);
        ll_draw_rect_fill(db, line_bytes, &a, color, opa, clip);
    }
    if(side & LL_BORDER_SIDE_BOTTOM) {
        ll_area_set(&a, sx, ey - width + 1, ex, ey);
        ll_draw_rect_fill(db, line_bytes, &a, color, opa, clip);
    }
    if(side & LL_BORDER_SIDE_LEFT) {
        ll_area_set(&a, sx, inner_y1, sx + width - 1, inner_y2);
        ll_draw_rect_fill(db, line_bytes, &a, color, opa, clip);
    }
    if(side & LL_BORDER_SIDE_RIGHT) {
        ll_area_set(&a, ex - width + 1, inner_y1, ex, inner_y2);
        ll_draw_rect_fill(db, line_bytes, &a, color, opa, clip);
    }
}





