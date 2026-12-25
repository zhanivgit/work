#include <stdio.h>
#include <stdint.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(65001);
    uint8_t  a8[4]  = {1, 2, 3, 4};
    uint16_t a16[4] = {1, 2, 3, 4};
    uint32_t a32[4] = {1, 2, 3, 4};

    // 统一转成 uintptr_t（专门存地址的整数类型）相减，直接得到相差的字节数
    printf("uint8_t[4]:  a8+1 步长 = %zu 字节,  &a8+1 步长 = %zu 字节\n",
           (size_t)((uintptr_t)(a8 + 1)  - (uintptr_t)a8),
           (size_t)((uintptr_t)(&a8 + 1) - (uintptr_t)&a8));

    printf("uint16_t[4]: a16+1 步长 = %zu 字节, &a16+1 步长 = %zu 字节\n",
           (size_t)((uintptr_t)(a16 + 1)  - (uintptr_t)a16),
           (size_t)((uintptr_t)(&a16 + 1) - (uintptr_t)&a16));

    printf("uint32_t[4]: a32+1 步长 = %zu 字节, &a32+1 步长 = %zu 字节\n",
           (size_t)((uintptr_t)(a32 + 1)  - (uintptr_t)a32),
           (size_t)((uintptr_t)(&a32 + 1) - (uintptr_t)&a32));

    // 核心原因：
    // a32  等价于 &a32[0]，类型是 uint32_t*，+1 跳过 1 个元素（4 字节）
    // &a32 的类型是 uint32_t (*)[4]，+1 跳过整个数组（4 * 4 = 16 字节）
    return 0;
}