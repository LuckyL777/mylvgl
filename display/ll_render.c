#include "ll_render.h"
#include "ll_area.h"
#include "ll_obj.h"
#include <stdlib.h>


static void ll_render_obj_clip(ll_obj_t *obj, uint8_t *draw_buf, int line_bytes, ll_area_t *area)
{
    if(obj == NULL) return;
    if(obj->flags & LL_OBJ_FLAG_HIDDEN) return;

    ll_area_t obj_screen;
    ll_obj_get_screen_coords(obj, &obj_screen);

    ll_area_t clipped_area;
    if(!ll_area_intersect_safe(&clipped_area, &obj_screen, area))
        return;

    if(obj->draw_cb != NULL)
        obj->draw_cb(obj, draw_buf, line_bytes, &clipped_area);
    
    ll_obj_t *child = obj->first_child;
    while(child)
    {
        ll_render_obj_clip(child, draw_buf, line_bytes, &clipped_area);
        child = child->next_sibling;
    }
}

static inline void ll_render_obj(ll_obj_t *obj, ll_disp_t *disp)
{
    if(obj == NULL) return;
    if(disp == NULL) return;
    
    uint8_t *draw_buf = disp->draw_buf;
    for(uint16_t i = 0; i < disp->inv_p; i++)
    {
        if(disp->inv_area_joined[i]) continue;
        ll_render_obj_clip(obj, draw_buf, disp->line_bytes, &disp->inv_areas[i]);
    }
}

void ll_render_all(ll_disp_t *disp)
{
    ll_render_obj(disp->act_scr, disp);
    ll_render_obj(disp->layer_top, disp);
    ll_render_obj(disp->layer_sys, disp);
}

