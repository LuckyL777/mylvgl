#ifndef LL_PERF_H
#define LL_PERF_H

// 初始化性能监控（创建 label 到 layer_sys）
void ll_perf_init(void);

// 每帧渲染完成后调用，计数 FPS
void ll_perf_mark_frame(void);

// idle 区间标记（包裹 usleep）
void ll_perf_idle_begin(void);
void ll_perf_idle_end(void);

#endif
