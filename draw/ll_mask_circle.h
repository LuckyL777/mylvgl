#ifndef LL_MASK_CIRCLE_H
#define LL_MASK_CIRCLE_H

#include <stdint.h>

// 圆查找表：1/4 圆（上半部分）
// 表索引 y 从 0（圆心所在行）到 radius（边缘行）
// x_start[y] = 该行圆弧左边界 x 偏移（相对圆心，整数部分）
// opa[y]     = 边缘像素透明度（0-255），用于抗锯齿
typedef struct {
    uint16_t radius;
    uint16_t *x_start;  // 长度 radius+1
    uint8_t  *opa;      // 长度 radius+1
} ll_circle_t;

// 获取指定半径的圆查找表（带缓存）
const ll_circle_t *ll_circle_get(uint16_t radius);

// 清理缓存
void ll_circle_cache_clear(void);

#endif
