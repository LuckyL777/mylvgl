#include "ll_img.h"
#include "ll_mem.h"
#include "ll_color.h"
#include "string.h"



static void  ll_img_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    ll_img_t *img = (ll_img_t *)obj;
    if(img->src == NULL) return;

    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);

    ll_draw_img(db, line_bytes, img->src, area.start_x, area.start_y, clip); 
}

ll_img_t *ll_img_create(ll_obj_t *parent, const ll_img_dsc_t *src)
{
    ll_img_t *img = ll_alloc(sizeof(ll_img_t));
    if(img == NULL) return NULL;

    memset(img, 0, sizeof(ll_img_t));
    img->obj.draw_cb = ll_img_draw;
    img->src = src;

    if(src != NULL) {
        img->obj.coords.end_x = src->header.w - 1;
        img->obj.coords.end_y = src->header.h - 1;
    }

    if(parent != NULL) {
        if(parent->first_child == NULL) {
            parent->first_child = &img->obj;
        } else {
            ll_obj_t *current = parent->first_child;
            while(current->next_sibling != NULL)
                current = current->next_sibling;
            current->next_sibling = &img->obj;
        }
    }
    img->obj.parent = parent;
    return img;
}

void ll_img_set_src(ll_img_t *img, const ll_img_dsc_t *src)
{
    if(img == NULL) return;
    ll_area_t old;
    ll_obj_get_screen_coords(&img->obj, &old);
    ll_obj_invalidate(&img->obj);
    img->src = src;
    if(src != NULL) {
        img->obj.coords.end_x = img->obj.coords.start_x + src->header.w - 1;
        img->obj.coords.end_y = img->obj.coords.start_y + src->header.h - 1;
    }
    ll_obj_invalidate(&img->obj);
}


