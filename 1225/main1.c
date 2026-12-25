#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

// void* 可以接收任意类型的指针；const 保护源数据不被误改
void *my_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    // s[0] = 0;  // 取消这行注释会直接编译报错，因为 s 指向只读数据

    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dst;
}

typedef struct {
    uint16_t id;
    int32_t  value;
} SensorData;

int main(void) {
    // 1. 拷贝 uint32_t 数组
    uint32_t arr_src[3] = {100, 200, 300};
    uint32_t arr_dst[3] = {0};
    my_memcpy(arr_dst, arr_src, sizeof(arr_src));
    printf("arr_dst: %u, %u, %u\n", arr_dst[0], arr_dst[1], arr_dst[2]);

    // 2. 拷贝结构体
    SensorData s1 = {.id = 7, .value = -500};
    SensorData s2 = {0};
    my_memcpy(&s2, &s1, sizeof(SensorData));
    printf("s2: id=%u, value=%d\n", s2.id, s2.value);

    return 0;
}