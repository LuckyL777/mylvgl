#include "ll_perf.h"
#include "ll_font.h"
#include "ll_color.h"
#include <time.h>
#include <stdio.h>

extern void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font,
                          const char *text, int16_t x, int16_t y, ll_color_t color, const ll_area_t *clip);

static uint32_t fps_cnt;
static uint32_t fps_current;
static uint32_t cpu_current;
static struct timespec window_start;

static uint32_t idle_us_sum;
static struct timespec idle_begin;

void ll_perf_init(void)
{
    clock_gettime(CLOCK_MONOTONIC, &window_start);
    fps_cnt = 0;
    fps_current = 0;
    cpu_current = 0;
    idle_us_sum = 0;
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
        fps_current = fps_cnt;
        if(window_us > 0) {
            cpu_current = 100 - (idle_us_sum * 100) / (uint32_t)window_us;
        }
        fps_cnt = 0;
        idle_us_sum = 0;
        window_start = now;
    }
}

void ll_perf_inv(ll_disp_t *disp, const ll_font_t *font)
{
    if(disp == NULL || font == NULL) return;

    static uint32_t last_fps = UINT32_MAX;
    static uint32_t last_cpu = UINT32_MAX;
    if(fps_current == last_fps && cpu_current == last_cpu) return;
    last_fps = fps_current;
    last_cpu = cpu_current;

    char buf[32];
    snprintf(buf, sizeof(buf), "%u FPS %u%%CPU", fps_current, cpu_current);

    int text_w = ll_text_get_width(font, buf);
    int text_h = font->glyph_bitmap ? font->line_height : font->char_h;

    int pad = 4;
    ll_area_t bg = {
        disp->vinfo.xres - text_w - pad * 2,
        disp->vinfo.yres - text_h - pad * 2,
        disp->vinfo.xres - 1,
        disp->vinfo.yres - 1
    };
    ll_disp_inv_area(disp, &bg);
}

void ll_perf_draw(ll_disp_t *disp, const ll_font_t *font)
{
    if(disp == NULL || font == NULL) return;

    char buf[32];
    snprintf(buf, sizeof(buf), "%u FPS %u%%CPU", fps_current, cpu_current);

    int text_w = ll_text_get_width(font, buf);
    int text_h = font->glyph_bitmap ? font->line_height : font->char_h;

    int pad = 4;
    int x0 = disp->vinfo.xres - text_w - pad * 2;
    int y0 = disp->vinfo.yres - text_h - pad * 2;

    ll_area_t bg = { x0, y0, x0 + text_w + pad * 2 - 1, y0 + text_h + pad * 2 - 1 };
    for(int y = bg.start_y; y <= bg.end_y; y++) {
        for(int x = bg.start_x; x <= bg.end_x; x++) {
            uint8_t *px = disp->draw_buf + y * disp->line_bytes + x * LL_BYTES_PER_PIXEL;
            px[0] = px[0] / 2;
            px[1] = px[1] / 2;
            px[2] = px[2] / 2;
        }
    }

    ll_area_t clip = { 0, 0, disp->vinfo.xres - 1, disp->vinfo.yres - 1 };
    ll_draw_label(disp->draw_buf, disp->line_bytes, font, buf,
                  x0 + pad, y0 + pad, LL_COLOR_WHITE, &clip);
}
