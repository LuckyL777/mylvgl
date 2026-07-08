#include "ll_img.h"
#include "ll_mem.h"
#include "string.h"

static void ll_img_constructor(const ll_obj_class_t *class_p ,ll_obj_t *obj){
    (void)class_p;
    ll_img_t *img = (ll_img_t *)obj;
}

static void  ll_img_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    ll_img_t *img = (ll_img_t *)obj;
    if(img->src == NULL) return;

    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);

    ll_draw_img(db, line_bytes, img->src, area.start_x, area.start_y, clip); 
}

const ll_obj_class_t ll_img_class = {
    .base_class = &ll_obj_class,
    .constructor = ll_img_constructor,
    .destructor = NULL,
    .event_cb = NULL,
    .draw_cb = ll_img_draw,
    .instance_size = sizeof(ll_img_t),
    .name = "img",
};

ll_img_t *ll_img_create(ll_obj_t *parent, const ll_img_dsc_t *src)
{
    ll_img_t *img = (ll_img_t *)ll_obj_create(&ll_img_class, parent);
    if(img == NULL) return NULL;
    img->src = src;
    if(src) {
        img->obj.coords.end_x = src->header.w - 1;
        img->obj.coords.end_y = src->header.h - 1;
    }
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


