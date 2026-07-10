#include "ll_perf.h"
#include "ll_font.h"
#include "ll_color.h"
#include "ll_mem.h"
#include "ll_label.h"
#include "ll_disp.h"
#include "ll_style.h"
#include <time.h>
#include <stdio.h>

static uint32_t fps_cnt;
static uint32_t fps_current;
static uint32_t cpu_current;
static struct timespec window_start;

static uint32_t idle_us_sum;
static struct timespec idle_begin;

static ll_label_t *perf_label;
static ll_style_t perf_style;

void ll_perf_init(void)
{
    clock_gettime(CLOCK_MONOTONIC, &window_start);
    fps_cnt = 0;
    fps_current = 0;
    cpu_current = 0;
    idle_us_sum = 0;

    ll_disp_t *disp = ll_disp_get_global();
    if(disp == NULL) return;

    perf_label = ll_label_create(disp->layer_top, "0 FPS 0%CPU", &ll_font_builtin);
    if(perf_label == NULL) return;

    // 预分配 32 字节缓冲区，避免后续 realloc
    ll_free(perf_label->text);
    perf_label->text = ll_alloc(32);
    if(perf_label->text) {
        snprintf(perf_label->text, 32, "0 FPS 0%%CPU");
    }

    int text_w = ll_text_get_width(&ll_font_builtin, perf_label->text);
    int text_h = ll_font_builtin.char_h;
    ll_obj_set_pos(&perf_label->obj, disp->xres - text_w - 12, disp->yres - text_h - 12);
}

void ll_perf_idle_begin(void)
{
    clock_gettime(CLOCK_MONOTONIC, &idle_begin);
}

void ll_perf_idle_end(void)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    idle_us_sum += (now.tv_sec - idle_begin.tv_sec) * 1000000
                 + (now.tv_nsec - idle_begin.tv_nsec) / 1000;
}

void ll_perf_mark_frame(void)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);

    long window_us = (now.tv_sec - window_start.tv_sec) * 1000000L
                   + (now.tv_nsec - window_start.tv_nsec) / 1000;

    fps_cnt++;

    if(window_us >= 1000000L) {
        uint32_t new_fps = fps_cnt;
        uint32_t new_cpu = 0;
        if(window_us > 0) {
            new_cpu = 100 - (idle_us_sum * 100) / (uint32_t)window_us;
        }

        if(new_fps != fps_current || new_cpu != cpu_current) {
            fps_current = new_fps;
            cpu_current = new_cpu;
            if(perf_label && perf_label->text) {
                ll_obj_invalidate(&perf_label->obj);  // 标记旧位置脏区
                snprintf(perf_label->text, 32, "%u FPS %u%%CPU", fps_current, cpu_current);
                ll_disp_t *d = ll_disp_get_global();
                int tw = ll_text_get_width(perf_label->font, perf_label->text);
                ll_obj_set_pos(&perf_label->obj, d->xres - tw - 12, d->yres - perf_label->font->char_h - 12);
            }
        } else if(perf_label) {
            // FPS 没变也重绘，避免被 overlay 覆盖后不刷新
            ll_obj_invalidate(&perf_label->obj);
        }

        fps_cnt = 0;
        idle_us_sum = 0;
        window_start = now;
    }
}
