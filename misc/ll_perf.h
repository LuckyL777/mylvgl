#ifndef LL_PERF_H
#define LL_PERF_H

#include "ll_disp.h"
#include "ll_font.h"

// 初始化性能监控
void ll_perf_init(void);

// 每帧渲染完成后调用，计数 FPS
void ll_perf_mark_frame(void);

// idle 区间标记（包裹 usleep）
void ll_perf_idle_begin(void);
void ll_perf_idle_end(void);

// 标记 perf 区域为脏（渲染前调用）
void ll_perf_inv(ll_disp_t *disp, const ll_font_t *font);

// 画性能数据到屏幕右下角（渲染后、present 前调用）
void ll_perf_draw(ll_disp_t *disp, const ll_font_t *font);

#endif
