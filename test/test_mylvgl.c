#include "ll_color.h"
#include "ll_obj.h"
#include "ll_render.h"
#include "ll_label.h"
#include "ll_font.h"
#include "ll_btn.h"
#include "ll_disp.h"
#include "ll_draw_buf.h"
#include "ll_style.h"
#include "ll_timer.h"
#include "ll_anim.h"
#include "ll_indev.h"
#include "ll_img.h"
#include "ll_checkbox.h"
#include "ll_switch.h"
#include "ll_slider.h"
#include "ll_dropdown.h"
#include "ll_perf.h"
#include <unistd.h>


extern const ll_img_dsc_t test_icon;
extern const ll_img_dsc_t test_qq;
extern const ll_font_t ll_font_simsun_16;
    ll_disp_t disp;
#include <stdio.h>
#include <time.h>

static void ll_btn_click_cb(ll_obj_t *obj,ll_event_t *event)
{
    if(obj == NULL) return;
    ll_btn_t *btn = (ll_btn_t *)obj;
    printf("click btn: %s\n", btn->label->text);
    ll_obj_t *root = ll_obj_create(&ll_obj_class, disp.layer_top);
    ll_obj_set_size(root, 50, 50);
    ll_obj_set_pos(root, 400, 300);
    root->flags |= LL_OBJ_FLAG_CLICKABLE;
    printf("root: %p\n", root);

}

static void ll_anim_cb_test(ll_anim_t *anim, void *user_data)
{
    if(anim == NULL) return;
    ll_obj_set_pos(user_data, anim->current_val, 300);
}

static void ll_timer_cb_test(ll_timer_t *timer, void *user_data)
{
    if(timer == NULL) return;
}

int main ()
{

    if(ll_disp_init(&disp) < 0) return -1;

    ll_indev_t indev;
    ll_indev_init(&indev, &disp);

    ll_draw_buf_t db;                                                      
    ll_draw_buf_init(&db, disp.xres, disp.yres, LL_BPP_BYTES);
    if(db.buf == NULL) return -1;
    disp.draw_buf = db.buf;   



    ll_obj_t *root = ll_obj_create(&ll_obj_class, NULL);
    disp.act_scr = root;
    ll_label_t *label = ll_label_create(root, "hello world", &ll_font_builtin);
    ll_label_t *label_cn = ll_label_create(root, "你好ABCD123", &ll_font_simsun_16);
    ll_btn_t *btn = ll_btn_create(root, "click me", &ll_font_builtin, 200, 50);
    ll_obj_add_event_cb(&btn->obj, ll_btn_click_cb, LL_EVENT_CLICKED, NULL);
    ll_btn_t *btn1 = ll_btn_create(root, "click me1", &ll_font_builtin, 100, 50);
    ll_obj_add_event_cb(&btn1->obj, ll_btn_click_cb, LL_EVENT_CLICKED, NULL);
    
    ll_img_t *icon = ll_img_create(&btn->obj, &test_icon);
    ll_obj_set_pos(&icon->obj, 180, 30);

    ll_img_t *qq = ll_img_create(root, &test_qq);
    ll_obj_set_pos(&qq->obj, 600, 0);

    ll_style_t style_root, style_btn_default, style_btn_pressed, style_label;
    ll_style_init(&style_root);
    ll_style_init(&style_btn_default);
    ll_style_init(&style_btn_pressed);
    ll_style_init(&style_label);
    ll_style_t style_flex;
    ll_style_init(&style_flex);

    ll_style_set_prop(&style_flex, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_RED});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_LAYOUT, (ll_style_value_t){.num = LL_LAYOUT_FLEX});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_FLEX_FLOW, (ll_style_value_t){.num = LL_FLEX_FLOW_ROW});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_FLEX_MAIN_PLACE, (ll_style_value_t){.num = LL_FLEX_PLACE_CENTER});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_FLEX_CROSS_PLACE, (ll_style_value_t){.num =  LL_FLEX_PLACE_CENTER});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_PAD_BOTTOM, (ll_style_value_t){.num = 0});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_PAD_TOP, (ll_style_value_t){.num = 0});
    ll_style_set_prop(&style_flex, LL_STYLE_PROP_FLEX_GAP, (ll_style_value_t){.num = 20});

    ll_obj_t *container = ll_obj_create(&ll_obj_class, root);
    ll_obj_add_style(container, &style_flex, LL_SELECTOR(LL_STATE_DEFAULT,  LL_PART_MAIN));
    ll_obj_set_size(container, 400, 200);
    ll_obj_set_pos(container, 200, 100);

    ll_btn_t *btn_a = ll_btn_create(container, "A", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_b = ll_btn_create(container, "B", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_c = ll_btn_create(container, "C", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_d = ll_btn_create(container, "D", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_e = ll_btn_create(container, "E", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_f = ll_btn_create(container, "F", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_g = ll_btn_create(container, "G", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_h = ll_btn_create(container, "B", &ll_font_builtin, 80, 30);
    ll_btn_t *btn_i = ll_btn_create(container, "C", &ll_font_builtin, 80, 30);
    
    root->flags |= LL_OBJ_FLAG_SCROLLABLE;
    root->flags |= LL_OBJ_FLAG_CLICKABLE;
    container->flags |= LL_OBJ_FLAG_SCROLLABLE;
    container->flags |= LL_OBJ_FLAG_CLICKABLE;

    ll_obj_add_style(&btn_a->obj, &style_btn_default, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_a->obj, &style_btn_pressed, LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn_b->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_b->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn_c->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_c->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));

    ll_obj_add_style(&btn_d->obj, &style_btn_default, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_d->obj, &style_btn_pressed, LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn_e->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_e->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn_f->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_f->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));


    ll_obj_add_style(&btn_g->obj, &style_btn_default, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_g->obj, &style_btn_pressed, LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn_h->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_h->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn_i->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn_i->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));

    ll_style_set_prop(&style_root, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_YELLOW});
    ll_style_set_prop(&style_btn_default, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_GRAY});
    ll_style_set_prop(&style_btn_pressed, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_RED});
    ll_style_set_prop(&style_label, LL_STYLE_PROP_TEXT_COLOR, (ll_style_value_t){.color = LL_COLOR_BLACK});
    ll_style_set_prop(&style_btn_default, LL_STYLE_PROP_RADIUS, (ll_style_value_t){.num = 0});
    ll_style_set_prop(&style_btn_pressed, LL_STYLE_PROP_RADIUS, (ll_style_value_t){.num = 10});
    ll_style_set_prop(&style_btn_default, LL_STYLE_PROP_BORDER_WIDTH, (ll_style_value_t){.num = 3});
    ll_style_set_prop(&style_btn_pressed, LL_STYLE_PROP_BORDER_WIDTH, (ll_style_value_t){.num = 3});
    ll_style_set_prop(&style_btn_default, LL_STYLE_PROP_TEXT_COLOR, (ll_style_value_t){.color = LL_COLOR_RED});
    ll_style_set_prop(&style_btn_pressed, LL_STYLE_PROP_TEXT_COLOR, (ll_style_value_t){.color = LL_COLOR_BLUE});
    ll_style_set_prop(&style_btn_default, LL_STYLE_PROP_BORDER_COLOR, (ll_style_value_t){.color = LL_COLOR_BLUE});
    ll_style_set_prop(&style_btn_pressed, LL_STYLE_PROP_BORDER_COLOR, (ll_style_value_t){.color = LL_COLOR_GREEN});
    ll_style_set_prop(&style_btn_default, LL_STYLE_PROP_BORDER_SIDE, (ll_style_value_t){.num = LL_BORDER_SIDE_TOP | LL_BORDER_SIDE_LEFT});
    ll_style_set_prop(&style_btn_pressed, LL_STYLE_PROP_BORDER_SIDE, (ll_style_value_t){.num = LL_BORDER_SIDE_FULL});


    ll_obj_add_style(root, &style_root, LL_SELECTOR(LL_STATE_DEFAULT,LL_PART_MAIN));

    ll_obj_add_style(&btn->obj, &style_btn_default, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn->obj, &style_btn_pressed, LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));
    ll_obj_add_style(&btn1->obj, &style_btn_default,LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&btn1->obj, &style_btn_pressed,LL_SELECTOR(LL_STATE_PRESSED, LL_PART_MAIN));

    ll_obj_add_style(&label->obj, &style_label, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&label_cn->obj, &style_label, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_set_pos(&label_cn->obj, 200, 0);

    ll_obj_set_pos(&btn->obj, 100, 300);
    ll_obj_set_pos(&btn1->obj, 150, 180);
    ll_obj_set_pos(&label->obj, 200, 200);
    ll_obj_set_pos(root, 0, 0);
    ll_obj_set_size(root, 2*disp.xres, 2*disp.yres);


    ll_style_t style_checkbox_default,style_checkbox_pressed, style_checkbox_checked;
    ll_style_init(&style_checkbox_default);
    ll_style_init(&style_checkbox_pressed);
    ll_style_init(&style_checkbox_checked);
    ll_style_set_prop(&style_checkbox_default, LL_STYLE_PROP_BORDER_COLOR, (ll_style_value_t){.color = LL_COLOR_BLUE});
    ll_style_set_prop(&style_checkbox_default, LL_STYLE_PROP_BORDER_WIDTH, (ll_style_value_t){.num = 3});
    ll_style_set_prop(&style_checkbox_pressed, LL_STYLE_PROP_BORDER_COLOR, (ll_style_value_t){.color = LL_COLOR_GREEN});
    ll_style_set_prop(&style_checkbox_pressed, LL_STYLE_PROP_BORDER_WIDTH, (ll_style_value_t){.num = 10});
    ll_style_set_prop(&style_checkbox_checked, LL_STYLE_PROP_BORDER_COLOR, (ll_style_value_t){.color = LL_COLOR_RED});
    ll_style_set_prop(&style_checkbox_checked, LL_STYLE_PROP_BORDER_WIDTH, (ll_style_value_t){.num = 20});
    
    ll_checkbox_t *checkbox = ll_checkbox_create(root, "test", &ll_font_builtin);
    ll_obj_set_pos(&checkbox->obj, 50, 50);
    ll_obj_add_style(&checkbox->obj, &style_checkbox_default, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_INDICATOR));
    ll_obj_add_style(&checkbox->label->obj, &style_label, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&checkbox->obj, &style_checkbox_pressed, LL_SELECTOR(LL_STATE_PRESSED, LL_PART_INDICATOR));
    ll_obj_add_style(&checkbox->obj, &style_checkbox_checked, LL_SELECTOR(LL_STATE_CHECKED, LL_PART_INDICATOR));



    ll_style_t style_switch, style_checked, style_switch_knob;
    ll_style_init(&style_switch);
    ll_style_init(&style_checked);
    ll_style_init(&style_switch_knob);
    ll_style_set_prop(&style_switch, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_BLUE});
    ll_style_set_prop(&style_checked, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_GREEN});
    ll_style_set_prop(&style_switch_knob, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_WHITE});

    ll_switch_t *switch_obj = ll_switch_create(root);
    ll_obj_set_pos(&switch_obj->obj, 50, 100);
    ll_obj_add_style(&switch_obj->obj, &style_switch, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&switch_obj->obj, &style_checked, LL_SELECTOR(LL_STATE_CHECKED, LL_PART_MAIN));
    ll_obj_add_style(&switch_obj->obj, &style_switch_knob, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_KNOB));

    ll_style_t style_slider, style_slider_knob;
    ll_style_init(&style_slider);
    ll_style_init(&style_slider_knob);
    ll_style_set_prop(&style_slider, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_BLUE});
    ll_style_set_prop(&style_slider_knob, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_WHITE});
    ll_style_set_prop(&style_slider_knob, LL_STYLE_PROP_BG_OPA, (ll_style_value_t){.num = 255});
    ll_style_set_prop(&style_slider_knob, LL_STYLE_PROP_RADIUS, (ll_style_value_t){.num = 10});

    ll_slider_t *slider_obj = ll_slider_create(root, 0, 100, 50);
    ll_obj_set_pos(&slider_obj->obj, 50, 350);
    ll_obj_add_style(&slider_obj->obj, &style_slider, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));
    ll_obj_add_style(&slider_obj->obj, &style_slider_knob, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_KNOB));

    // Dropdown
    ll_dropdown_t *dd = ll_dropdown_create(root);
    ll_dropdown_set_options(dd, "Option A\nOption B\nOption C");
    ll_dropdown_set_font(dd, &ll_font_builtin);
    ll_obj_set_pos(&dd->obj, 300, 350);
    ll_style_t style_dd;
    ll_style_init(&style_dd);
    ll_style_set_prop(&style_dd, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = LL_COLOR_WHITE});
    ll_style_set_prop(&style_dd, LL_STYLE_PROP_TEXT_COLOR, (ll_style_value_t){.color = LL_COLOR_BLACK});
    ll_style_set_prop(&style_dd, LL_STYLE_PROP_RADIUS, (ll_style_value_t){.num = 4});
    ll_style_set_prop(&style_dd, LL_STYLE_PROP_BORDER_WIDTH, (ll_style_value_t){.num = 1});
    ll_style_set_prop(&style_dd, LL_STYLE_PROP_BORDER_COLOR, (ll_style_value_t){.color = LL_COLOR_GRAY});
    ll_obj_add_style(&dd->obj, &style_dd, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));

    // 全屏半透明叠加层，压测 alpha 混合帧率
    ll_obj_t *overlay = ll_obj_create(&ll_obj_class, root);
    ll_obj_set_size(overlay, disp.xres, disp.yres);
    ll_obj_set_pos(overlay, 0, 0);
    ll_style_t style_overlay;
    ll_style_init(&style_overlay);
    ll_style_set_prop(&style_overlay, LL_STYLE_PROP_BG_COLOR, (ll_style_value_t){.color = 0x000000});
    ll_style_set_prop(&style_overlay, LL_STYLE_PROP_BG_OPA, (ll_style_value_t){.num = 128});
    ll_obj_add_style(overlay, &style_overlay, LL_SELECTOR(LL_STATE_DEFAULT, LL_PART_MAIN));

    ll_render_all(&disp);

    // 初始渲染写满所有 fb buffer
    for(int i = 0; i < LL_BUF_MODE; i++) {
        ll_disp_flush_full(&disp, disp.draw_buf);
        ll_disp_swap(&disp);
    }
    ll_disp_clear_inv(&disp);

    ll_timer_create(100, false, ll_timer_cb_test, &label->obj);
    ll_anim_create(0, 400, 1000,LL_EASING_EASE_IN_OUT, ll_anim_cb_test, btn);

    ll_perf_init();

    while(1){
        ll_timer_handle();
        ll_anim_handle();
        ll_indev_process(&indev);

        if(disp.inv_p > 0) {
            ll_disp_inv_join(&disp);
            ll_render_all(&disp);

            ll_disp_present(&disp);
            ll_disp_clear_inv(&disp);

            ll_perf_mark_frame();
        }else {
          ll_perf_idle_begin();
          usleep(1000);
          ll_perf_idle_end();
        }
    }
}
