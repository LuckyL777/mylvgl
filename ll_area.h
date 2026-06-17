#ifndef LL_AREA_H
#define LL_AREA_H

#include <stdint.h>
#include <stdbool.h>

typedef struct ll_area{
    uint16_t start_x;
    uint16_t start_y;
    uint16_t end_x;
    uint16_t end_y;
}ll_area_t;


static inline void ll_area_set(ll_area_t *area,uint16_t start_x,uint16_t start_y,uint16_t end_x,uint16_t end_y)
{
    area->start_x = start_x;
    area->start_y = start_y;
    area->end_x = end_x;
    area->end_y = end_y;
}

static inline void ll_area_copy(ll_area_t *dest, const ll_area_t *src)  
{
    dest->start_x = src->start_x;
    dest->start_y = src->start_y;
    dest->end_x = src->end_x;
    dest->end_y = src->end_y;
}


static inline uint16_t ll_area_get_width(const ll_area_t *area)
{
    return area->end_x - area->start_x + 1;
}

static inline uint16_t ll_area_get_height(const ll_area_t *area)
{
    return area->end_y - area->start_y + 1;
}

static inline void ll_area_set_width(ll_area_t *area,uint16_t width)
{
    area->end_x = area->start_x + width - 1;
}

static inline void ll_area_set_height(ll_area_t *area,uint16_t height)
{
    area->end_y = area->start_y + height - 1;
}

static inline void ll_area_set_pos(ll_area_t *area,uint16_t x,uint16_t y)
{
    uint16_t w = area->end_x - area->start_x + 1;
    uint16_t h = area->end_y - area->start_y + 1;
    area->start_x = x;
    area->start_y = y;
    area->end_x = x + w - 1;
    area->end_y = y + h - 1;
}


static inline void ll_area_move(ll_area_t *area,uint16_t dx,uint16_t dy)      
{
    area->start_x += dx;
    area->start_y += dy;
    area->end_x += dx;
    area->end_y += dy;
}

static inline bool ll_area_is_point_in(const ll_area_t *area,uint16_t x,uint16_t y)
{
    return (x >= area->start_x && x <= area->end_x &&
            y >= area->start_y && y <= area->end_y);
}

static inline bool ll_area_is_overlap(const ll_area_t *area1,const ll_area_t *area2){
    return (area1->end_x >= area2->start_x &&
            area1->start_y <= area2->end_y &&
            area1->start_x <= area2->end_x &&
            area1->end_y >= area2->start_y);
}

static inline bool ll_area_is_disjoint(const ll_area_t *area1,const ll_area_t *area2)
{
    return (area1->end_x <= area2->start_x ||
            area1->start_y >= area2->end_y ||
            area1->start_x >= area2->end_x ||
            area1->end_y <= area2->start_y);
}

static inline bool ll_area_is_contain(const ll_area_t *area1,const ll_area_t *area2)
{
    return (area1->start_x <= area2->start_x &&
            area1->end_x >= area2->end_x &&
            area1->start_y <= area2->start_y &&
            area1->end_y >= area2->end_y);
}



static inline void ll_area_join(ll_area_t *result,const ll_area_t *area1,const ll_area_t *area2)
{
    result->start_x = area1->start_x > area2->start_x ? area2->start_x : area1->start_x;
    result->start_y = area1->start_y > area2->start_y ? area2->start_y : area1->start_y;
    result->end_x = area1->end_x > area2->end_x ? area1->end_x : area2->end_x;
    result->end_y = area1->end_y > area2->end_y ? area1->end_y : area2->end_y;
}

static inline void ll_area_intersect(ll_area_t *result,const ll_area_t *area1,const ll_area_t *area2)
{
    result->start_x = area1->start_x > area2->start_x ? area1->start_x : area2->start_x;
    result->start_y = area1->start_y > area2->start_y ? area1->start_y : area2->start_y;
    result->end_x = area1->end_x < area2->end_x ? area1->end_x : area2->end_x;
    result->end_y = area1->end_y < area2->end_y ? area1->end_y : area2->end_y;
}
static inline bool ll_area_intersect_safe(ll_area_t *result,const ll_area_t *area1,const ll_area_t *area2)
{
    if(ll_area_is_disjoint(area1, area2)) return false;
    result->start_x = area1->start_x > area2->start_x ? area1->start_x : area2->start_x;
    result->start_y = area1->start_y > area2->start_y ? area1->start_y : area2->start_y;
    result->end_x = area1->end_x < area2->end_x ? area1->end_x : area2->end_x;
    result->end_y = area1->end_y < area2->end_y ? area1->end_y : area2->end_y;
    return true;
}






static inline void ll_area_set_center(ll_area_t *area,uint16_t x,uint16_t y)
{
    uint16_t w = area->end_x - area->start_x + 1;
    uint16_t h = area->end_y - area->start_y + 1;
    area->start_x = x - w / 2;
    area->start_y = y - h / 2;
    area->end_x = area->start_x + w - 1;
    area->end_y = area->start_y + h - 1;
}

#endif
