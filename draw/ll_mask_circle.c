#include "ll_mask_circle.h"
#include "ll_mem.h"
#include <string.h>

#define CIRCLE_CACHE_MAX 8

static ll_circle_t circle_cache[CIRCLE_CACHE_MAX];
static int cache_count = 0;

// 整数平方根（二分法）
static uint16_t isqrt(uint32_t n)
{
    if(n == 0) return 0;
    uint16_t lo = 1, hi = n < 65536 ? n : 65535;
    while(lo < hi) {
        uint16_t mid = (lo + hi + 1) >> 1;
        if((uint32_t)mid * mid <= n) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// 生成 1/4 圆查找表（Bresenham + 亚像素抗锯齿）
// 表覆盖从圆心到边缘的每一行
// x_start[y]: 圆弧左边界距圆心的偏移（整数）
// opa[y]:     边缘像素透明度（0=完全透明, 255=完全不透明）
static ll_circle_t *ll_circle_create(uint16_t radius)
{
    if(radius == 0) return NULL;

    ll_circle_t *c = ll_alloc(sizeof(ll_circle_t));
    if(!c) return NULL;

    c->radius = radius;
    c->x_start = ll_alloc((radius + 1) * sizeof(uint16_t));
    c->opa = ll_alloc((radius + 1) * sizeof(uint8_t));
    if(!c->x_start || !c->opa) {
        ll_free(c->x_start);
        ll_free(c->opa);
        ll_free(c);
        return NULL;
    }

    uint32_t r2 = (uint32_t)radius * radius;

    for(uint16_t y = 0; y <= radius; y++) {
        // 精确的圆弧 x 坐标（浮点值的整数部分）
        // x_exact = sqrt(r² - y²)
        uint16_t x = isqrt(r2 - (uint32_t)y * y);

        c->x_start[y] = x;

        // 亚像素精度的透明度
        // x_frac = x_exact 的小数部分 = x_exact - x
        // opa = x_frac * 255
        // 用整数运算：opa = ((r² - y² - x²) * 255) / (2x + 1)
        uint32_t x2 = (uint32_t)x * x;
        uint32_t diff = r2 - (uint32_t)y * y - x2;
        uint32_t denom = 2 * (uint32_t)x + 1;

        if(denom == 0) {
            c->opa[y] = 255;
        } else {
            uint32_t opa_val = (diff * 255 + denom / 2) / denom;
            if(opa_val > 255) opa_val = 255;
            c->opa[y] = (uint8_t)opa_val;
        }
    }
    return c;
}

const ll_circle_t *ll_circle_get(uint16_t radius)
{
    if(radius == 0) return NULL;

    // 查找缓存
    for(int i = 0; i < cache_count; i++) {
        if(circle_cache[i].radius == radius)
            return &circle_cache[i];
    }

    // 创建新表
    ll_circle_t *c = ll_circle_create(radius);
    if(!c) return NULL;

    // 加入缓存
    if(cache_count < CIRCLE_CACHE_MAX) {
        circle_cache[cache_count] = *c;
        ll_free(c);  // 只释放结构体，数据保留
        cache_count++;
        return &circle_cache[cache_count - 1];
    }

    // 缓存满，直接返回（不缓存）
    return c;
}

void ll_circle_cache_clear(void)
{
    for(int i = 0; i < cache_count; i++) {
        ll_free(circle_cache[i].x_start);
        ll_free(circle_cache[i].opa);
    }
    cache_count = 0;
    memset(circle_cache, 0, sizeof(circle_cache));
}
