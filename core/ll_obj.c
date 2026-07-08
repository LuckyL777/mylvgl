#include "ll_obj.h"
#include "ll_mem.h"
#include "ll_area.h"
#include "ll_disp.h"
#include "ll_style.h"
#include <stdio.h>
#include <string.h>



extern void ll_draw_rect_fill(uint8_t *fb, int line_bytes,const ll_area_t *area, ll_color_t color, uint8_t opa, const ll_area_t * clip);
extern void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip);
void ll_obj_layout_flex(ll_obj_t *obj);
void ll_obj_update_layout(ll_obj_t *obj);

static void ll_obj_draw_scrollbar(ll_obj_t *obj, uint8_t *db, int line_bytes,  const ll_area_t *area, const ll_area_t  *clip)
{
    int16_t view_h = area->end_y - area->start_y + 1;
    int16_t view_w = area->end_x - area->start_x + 1;
    int16_t content_h = ll_obj_get_content_height(obj);
    int16_t content_w = ll_obj_get_content_width(obj);
    if(content_h > view_h)
    {
        int16_t sb_h = view_h * view_h / content_h;
        int16_t max_sy = content_h - view_h;
        int16_t overscroll_y = 0;
        if(obj->scroll.y < 0) {
            overscroll_y = -obj->scroll.y;           
        } else if(obj->scroll.y > max_sy) {
            overscroll_y = obj->scroll.y - max_sy;   
        }
        if(overscroll_y > 0) {
            int16_t shrink = overscroll_y * sb_h / view_h;
            sb_h -= shrink;
        }
        if(sb_h < SB_HEIGHT) sb_h = SB_HEIGHT; 

        int16_t sb_y = 0;
        if(max_sy > 0 && obj->scroll.y > 0 && obj->scroll.y <= max_sy) {
            sb_y = obj->scroll.y * (view_h - sb_h) / max_sy;
        } else if(obj->scroll.y < 0) {
            sb_y = 0;
        } else if(obj->scroll.y > max_sy) {
            sb_y = view_h - sb_h;
        }

        ll_area_t sb = {
            .start_x = area->end_x - SB_WIDTH,
            .start_y = area->start_y + sb_y,
            .end_x = area->end_x,
            .end_y = area->start_y + sb_y + sb_h - 1,
        };
        ll_draw_fill_radius(db, line_bytes, &sb, SB_COLOR, SB_OPA, 3, clip);
    }
    if(content_w > view_w)
    {
        int16_t sb_w = view_w * view_w / content_w;
        int16_t max_sx = content_w - view_w;
        int16_t overscroll_x = 0;
        if(obj->scroll.x < 0) {
            overscroll_x = -obj->scroll.x;
        } else if(obj->scroll.x > max_sx) {
            overscroll_x = obj->scroll.x - max_sx;
        }
        if(overscroll_x > 0) {
            int16_t shrink = overscroll_x * sb_w / view_w;
            sb_w -= shrink;
        }
        if(sb_w < SB_HEIGHT) sb_w = SB_HEIGHT;


        int16_t sb_x = 0;
        if(max_sx > 0 && obj->scroll.x > 0 && obj->scroll.x <= max_sx) {
            sb_x = obj->scroll.x * (view_w - sb_w) / max_sx;
        } else if(obj->scroll.x < 0) {
            sb_x = 0;
        } else if(obj->scroll.x > max_sx) {
            sb_x = view_w - sb_w;
        }

        ll_area_t sb = {
            .start_x = area->start_x + sb_x,
            .start_y = area->end_y - SB_WIDTH,
            .end_x = area->start_x + sb_x + sb_w - 1,
            .end_y = area->end_y,
        };
        ll_draw_fill_radius(db, line_bytes, &sb, SB_COLOR, SB_OPA, 3, clip);
    }
}

static void ll_obj_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t * clip)
{
    if(obj == NULL){
        return;
    }
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);
    ll_style_value_t val = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t r = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_RADIUS);
    ll_style_value_t opa = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_OPA);
    if(r.num > 0)
    {
        ll_draw_fill_radius(db, line_bytes, &area, val.color, opa.num, r.num, clip);
    }else {
        ll_draw_rect_fill(db, line_bytes, &area, val.color, opa.num, clip);
    }
    if(obj->flags & LL_OBJ_FLAG_SCROLLABLE)
    {
        ll_obj_draw_scrollbar(obj, db, line_bytes, &area, clip);
    }

    
}

const ll_obj_class_t ll_obj_class = {
    .base_class = NULL,
    .constructor = NULL,
    .destructor = NULL,
    .event_cb = NULL,
    .draw_cb = ll_obj_draw,
    .instance_size = sizeof(ll_obj_t),
    .name = "ll_obj",
};

static void ll_obj_constructor(const ll_obj_class_t *class_p, ll_obj_t *obj)
{
    if(class_p->base_class != NULL)
    {
        ll_obj_constructor(class_p->base_class, obj);  
    }
    if(class_p->constructor)
    {
        class_p->constructor(class_p,obj);
    }
}

ll_obj_t *ll_obj_create(const ll_obj_class_t *class_p, ll_obj_t *parent)
{
    ll_obj_t *obj = (ll_obj_t *)ll_alloc(class_p->instance_size);
    if(obj == NULL) return NULL;
    memset(obj, 0, class_p->instance_size);
    obj->parent = parent;
    if(parent != NULL)
    {
        if(parent->first_child == NULL)
        {
            parent->first_child = obj;
        }else
        {
            ll_obj_t *current = parent->first_child;
            while(current->next_sibling != NULL)
                current = current->next_sibling;         
            current->next_sibling = obj;
        }
    }
    obj->draw_cb = class_p->draw_cb;
    ll_obj_constructor(class_p, obj);
    return obj;
}

void ll_obj_del(ll_obj_t *obj)
{
    if(obj == NULL){
        return;
    }

    if(obj->parent != NULL)
    {
        if(obj->parent->first_child != obj)
        {
            ll_obj_t *current = obj->parent->first_child;
            while(current->next_sibling != obj)
                current = current->next_sibling;
            current->next_sibling = obj->next_sibling;
        }else
        {
            obj->parent->first_child = obj->next_sibling;
        }   
    }

    ll_obj_t *child = obj->first_child;
    while(child != NULL)
    {
        ll_obj_t *next = child->next_sibling;
        ll_obj_del(child);
        child = next;
    }
    ll_free(obj->styles);
    ll_free(obj->event_dsc);
    ll_free(obj);
}

void ll_obj_get_screen_coords(ll_obj_t *obj, ll_area_t *screen)
{
    if(obj == NULL || screen == NULL){
        return;
    }
    screen->start_x = obj->coords.start_x;
    screen->start_y = obj->coords.start_y;
    screen->end_x = obj->coords.end_x;
    screen->end_y = obj->coords.end_y;
    ll_obj_t *current = obj->parent;
    while(current != NULL)
    {
        int32_t off_x = (int32_t)current->coords.start_x - current->scroll.x;
        int32_t off_y = (int32_t)current->coords.start_y - current->scroll.y;
        screen->start_x += off_x;
        screen->start_y += off_y;
        screen->end_x += off_x;
        screen->end_y += off_y;
        current = current->parent;
    }

}

void ll_obj_set_pos(ll_obj_t *obj,int16_t x,int16_t y)
{
    if(obj == NULL){
        return;
    }
    int16_t cur_x = obj->coords.start_x;
    int16_t cur_y = obj->coords.start_y;
    if(x == cur_x && y == cur_y) return;

   ll_area_t old;
   ll_obj_get_screen_coords(obj, &old);
   ll_area_set_pos(&obj->coords, x, y);
   ll_obj_update_layout(obj);
   ll_obj_invalidate(obj);
   ll_disp_inv_area(ll_disp_get_global(), &old);      
}


void ll_obj_set_size(ll_obj_t *obj, uint16_t w, uint16_t h)
{
    if(obj == NULL){
        return;
    }
    ll_area_t old;
    ll_obj_get_screen_coords(obj, &old);
    ll_area_set_width(&obj->coords,w);
    ll_area_set_height(&obj->coords,h);
    ll_obj_invalidate(obj);
    ll_disp_inv_area(ll_disp_get_global(), &old);
    ll_obj_update_layout(obj);
}

void ll_obj_invalidate(ll_obj_t *obj)
{
    if(obj == NULL){
        return;
    }
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);
    ll_disp_inv_area(ll_disp_get_global(), &area);
}



void ll_obj_add_state(ll_obj_t *obj, ll_state_t state)
{
    if(obj == NULL){
        return;
    }
    obj->state |= state;
    ll_obj_invalidate(obj);
}

void ll_obj_clear_state(ll_obj_t *obj, ll_state_t state)
{
    if(obj == NULL){
        return;
    }
    obj->state &= ~state;
    ll_obj_invalidate(obj);
}

bool ll_obj_has_state(const ll_obj_t *obj, ll_state_t state)
{
    if(obj == NULL){
        return false;
    }
    return (obj->state & state) != 0;
}

ll_state_t ll_obj_get_state(const ll_obj_t *obj)
{
    if(obj == NULL){
        return 0;
    }
    return obj->state;
}

void ll_obj_add_event_cb(ll_obj_t *obj, ll_event_cb_t cb, ll_event_code_t code, void *user_data)
{
    if(obj == NULL || cb == NULL ){
        return;
    }
    if(obj->event_dsc == NULL){
        obj->event_dsc = ll_alloc(sizeof(ll_event_dsc_t));
    }
    else{
        obj->event_dsc = realloc(obj->event_dsc, (obj->event_dsc_cnt + 1) * sizeof(ll_event_dsc_t));
    }

    uint8_t count = obj->event_dsc_cnt;

    obj->event_dsc[count].cb = cb;
    obj->event_dsc[count].user_data = user_data;
    obj->event_dsc[count].filter = code;
    obj->event_dsc_cnt++;
}



void ll_event_send(ll_obj_t *obj, ll_event_code_t code, void *param)
{
    if(obj == NULL || obj->event_dsc == NULL){
        return;
    }
    ll_event_t event;
    event.original_target = obj;
    event.current_target = obj;
    event.code = code;
    event.user_data = NULL;
    event.param = param;
    event.stop_bubbling = 0;

    while(event.current_target != NULL)
    {
        event.deleted = 0;
        for(int i= 0; i < event.current_target->event_dsc_cnt; i++)
        {    
            ll_event_dsc_t *dsc = &event.current_target->event_dsc[i];
            if(dsc->filter == event.code)
            {
                event.user_data = dsc->user_data;
                dsc->cb(event.current_target,&event);
                if(event.deleted)
                {
                    return;
                }
            }
                       
        }
        if(event.stop_bubbling)
        {
            break;
        }
        event.current_target = event.current_target->parent;
    }
}


void ll_obj_add_style(ll_obj_t *obj, ll_style_t *style, uint32_t selector)
{
    if(obj->styles == NULL){
        obj->styles = ll_alloc(sizeof(ll_obj_style_t));
    }
    else{
        obj->styles = realloc(obj->styles, (obj->style_cnt + 1) * sizeof(ll_obj_style_t));
    }
    obj->styles[obj->style_cnt].style = style;
    obj->styles[obj->style_cnt].selector = selector;
    obj->style_cnt++;
}


ll_style_value_t ll_obj_get_style_prop(ll_obj_t *obj, ll_part_t part, ll_style_prop_t prop)
{
    ll_style_value_t result;
    int32_t weight = -1;
    for(int i = 0; i < obj->style_cnt; i++)
    {
        ll_obj_style_t *s = &obj->styles[i];
        if( !(s->style->has_group & (1 <<( prop >> 4))))
        {
            continue;
        }
        if( (s->selector & 0xFF0000) != part )
        {
            continue;
        }
        uint32_t state_act = s->selector & 0xFFFF;
        uint32_t state_inv = state_act & ~obj->state;
        if( state_inv != 0 )
        {
            continue;
        }
        if((int32_t)state_act > weight)
        {
            ll_style_value_t tmp;
            if(ll_style_get_prop(s->style, prop, &tmp) == LL_STYLE_RES_FOUND)
            {
                weight = state_act;
                result = tmp;
            }
        }
    }
    if(weight >= 0)
    {
        return result;
    }
    if(obj->parent) {
        return ll_obj_get_style_prop(obj->parent, part, prop);
    }

    switch(prop) {

        case LL_STYLE_PROP_BG_COLOR: return (ll_style_value_t){.color = LL_COLOR_RED};
        case LL_STYLE_PROP_RADIUS: return (ll_style_value_t){.num = 0};
        case LL_STYLE_PROP_BG_OPA: return (ll_style_value_t){.num = 255};
        case LL_STYLE_PROP_TEXT_COLOR: return (ll_style_value_t){.color = LL_COLOR_BLACK};


        case LL_STYLE_PROP_BORDER_COLOR: return (ll_style_value_t){.color = LL_COLOR_BLACK};
        case LL_STYLE_PROP_BORDER_WIDTH: return (ll_style_value_t){.num = 0};
        case LL_STYLE_PROP_BORDER_SIDE:  return (ll_style_value_t){.num = LL_BORDER_SIDE_FULL};


        case LL_STYLE_PROP_LAYOUT:        return (ll_style_value_t){.num = LL_LAYOUT_NONE};
        case LL_STYLE_PROP_FLEX_FLOW:     return (ll_style_value_t){.num = LL_FLEX_FLOW_ROW};
        case LL_STYLE_PROP_FLEX_MAIN_PLACE:  return (ll_style_value_t){.num = LL_FLEX_PLACE_START};
        case LL_STYLE_PROP_FLEX_CROSS_PLACE: return (ll_style_value_t){.num = LL_FLEX_PLACE_START};
        case LL_STYLE_PROP_FLEX_GAP:      return (ll_style_value_t){.num = 0};


        default: return (ll_style_value_t){.num = 0};
    }

}



void ll_obj_remove_style(ll_obj_t *obj, ll_style_t *style, uint32_t selector)
{
    for(int i = 0; i < obj->style_cnt; i++) {
        if(obj->styles[i].style == style && obj->styles[i].selector == selector) {
            // 把最后一个搬到被删位置（O(1)）
            int last = obj->style_cnt - 1;
            if(i != last) {
                obj->styles[i] = obj->styles[last];
            }
            obj->style_cnt--;
            ll_obj_invalidate(obj);
            return;
        }
    }
}

void ll_obj_layout_flex(ll_obj_t *obj)
{
    if(obj == NULL) return;
    ll_style_value_t layout = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_LAYOUT);
    if(layout.num != LL_LAYOUT_FLEX) return;
    ll_style_value_t flow = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_FLEX_FLOW);
    ll_style_value_t main_place = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_FLEX_MAIN_PLACE);
    ll_style_value_t cross_place = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_FLEX_CROSS_PLACE);
    ll_style_value_t gap = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_FLEX_GAP);
    ll_style_value_t pad_top = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_PAD_TOP);
    ll_style_value_t pad_bottom = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_PAD_BOTTOM);
    ll_style_value_t pad_left = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_PAD_LEFT);
    ll_style_value_t pad_right = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_PAD_RIGHT);
    // 1. 遍历子对象，收集 size，计算总长度
    uint16_t total_main = 0;  // 子对象主轴总长度
    uint16_t count = 0;
    ll_obj_t *child = obj->first_child;
    while(child) {
        uint16_t w = child->coords.end_x - child->coords.start_x + 1;
        uint16_t h = child->coords.end_y - child->coords.start_y + 1;
        if(flow.num == LL_FLEX_FLOW_ROW)
            total_main += w;
        else
            total_main += h;
        count++;
        child = child->next_sibling;
    }
    if(count > 1 && main_place.num != LL_FLEX_PLACE_SPACE_BETWEEN) {
      total_main += gap.num * (count - 1);
    }
    
    // 2. 计算主轴起始偏移
    uint16_t parent_w = obj->coords.end_x - obj->coords.start_x + 1;
    uint16_t parent_h = obj->coords.end_y - obj->coords.start_y + 1;
    uint16_t main_size = (flow.num == LL_FLEX_FLOW_ROW) ? parent_w - pad_left.num - pad_right.num : parent_h - pad_top.num - pad_bottom.num;
    uint16_t main_offset = 0;
    switch(main_place.num) {
        case LL_FLEX_PLACE_START: main_offset = 0; break;
        case LL_FLEX_PLACE_CENTER: 
        if(total_main <= main_size){
            main_offset = (main_size - total_main) / 2 ; 
        }else{
            main_offset = 0; 
        }break;
        case LL_FLEX_PLACE_END: main_offset = (total_main < main_size) ? main_size - total_main : 0; break;
        case LL_FLEX_PLACE_SPACE_BETWEEN: main_offset = 0; break;
    }
    if(main_place.num == LL_FLEX_PLACE_SPACE_BETWEEN && count > 1)
    {
        gap.num = (main_size - (total_main)) / (count - 1);
    }
    main_offset +=  (flow.num == LL_FLEX_FLOW_ROW) ? pad_left.num : pad_top.num;
    // 3. 遍历子对象，设置位置
    uint16_t pos = main_offset;
    child = obj->first_child;
    while(child) {
        uint16_t w = child->coords.end_x - child->coords.start_x + 1;
        uint16_t h = child->coords.end_y - child->coords.start_y + 1;
        uint16_t main_len = (flow.num == LL_FLEX_FLOW_ROW) ? w : h;
        uint16_t cross_len = (flow.num == LL_FLEX_FLOW_ROW) ? h : w;
        uint16_t cross_size = (flow.num == LL_FLEX_FLOW_ROW) ? parent_h - pad_top.num - pad_bottom.num : parent_w - pad_left.num - pad_right.num;
        uint16_t cross_offset = 0;
        switch(cross_place.num) { 
            case LL_FLEX_PLACE_START: cross_offset = 0; break;
            case LL_FLEX_PLACE_CENTER: 
            if(cross_len <= cross_size){
                cross_offset = (cross_size - cross_len) / 2; 
            }else{
                cross_offset = 0; 
            } break;
            case LL_FLEX_PLACE_END: cross_offset = (cross_len < cross_size) ? cross_size - cross_len : 0; break;
            case LL_FLEX_PLACE_STRETCH: {
                cross_offset = 0;
                if(flow.num == LL_FLEX_FLOW_ROW)
                    child->coords.end_y = parent_h - pad_bottom.num - 1;
                else
                    child->coords.end_x = parent_w - pad_right.num - 1;
                ll_obj_invalidate(child);

            };break;
        }
        cross_offset +=  (flow.num == LL_FLEX_FLOW_ROW) ? pad_top.num : pad_left.num;

        if(flow.num == LL_FLEX_FLOW_ROW)
            ll_obj_set_pos(child, pos, cross_offset);
        else
            ll_obj_set_pos(child, cross_offset, pos);

        pos += main_len + gap.num;
        child = child->next_sibling;
    }
}

void ll_obj_update_layout(ll_obj_t *obj)
{
    if(obj == NULL) return;
    ll_obj_t *child = obj->first_child;
    while(child)
    {
        ll_style_value_t layout = ll_obj_get_style_prop(child, LL_PART_MAIN, LL_STYLE_PROP_LAYOUT);
        if(layout.num == LL_LAYOUT_FLEX) ll_obj_layout_flex(child);
        child = child->next_sibling;
    }
}


int16_t ll_obj_get_content_height(ll_obj_t *obj)
{
    if(obj == NULL || obj->first_child == NULL) return 0;
    int16_t max_y = 0;
    ll_obj_t *child = obj->first_child;
    while(child) {
        int16_t child_end = child->coords.end_y;
        if(child_end > max_y) max_y = child_end;
        child = child->next_sibling;
    }
    return max_y;
}

int16_t ll_obj_get_content_width(ll_obj_t *obj)
{
    if(obj == NULL || obj->first_child == NULL) return 0;
    int16_t max_x = 0;
    ll_obj_t *child = obj->first_child;
    while(child) {
        int16_t child_end = child->coords.end_x;
        if(child_end > max_x) max_x = child_end;
        child = child->next_sibling;
    }
    return max_x;
}

void ll_obj_scroll_by(ll_obj_t *obj, int16_t dx, int16_t dy)
{
    if(obj == NULL) return;
    int16_t content_h = ll_obj_get_content_height(obj);
    int16_t container_h = obj->coords.end_y - obj->coords.start_y + 1;
    int max_y = content_h - container_h;
    if(max_y < 0) max_y = 0;

    int16_t content_w = ll_obj_get_content_width(obj);
    int16_t container_w = obj->coords.end_x - obj->coords.start_x + 1;
    int max_x = content_w - container_w;
    if(max_x < 0) max_x = 0;

    int16_t new_y = obj->scroll.y + dy;
    if(new_y < 0)
    {
        dy = dy / (1 + (-new_y)/DAMPING_FACTOR);
    }else if(new_y > max_y) 
    {
        dy = dy / (1 + (new_y - max_y)/DAMPING_FACTOR);
    }

    int16_t new_x = obj->scroll.x + dx;
    if(new_x < 0)
    {
        dx = dx / (1 + (-new_x)/DAMPING_FACTOR);
    }else if(new_x > max_x) 
    {
        dx = dx / (1 + (new_x - max_x)/DAMPING_FACTOR);
    }

    obj->scroll.x += dx;
    obj->scroll.y += dy;
    ll_obj_invalidate(obj);
}







