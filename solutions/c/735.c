// 735. Asteroid Collision
#include "common.h"

int* asteroidCollision(int* asteroids, int asteroidsSize, int* returnSize) {
    // 使用栈来模拟小行星碰撞的过程
    int* stack = (int*)malloc(sizeof(int) * asteroidsSize);
    int top = 0;  // 栈顶（元素个数）

    for (int idx = 0; idx < asteroidsSize; idx++) {
        int asteroid = asteroids[idx];
        stack[top++] = asteroid;  // 将当前小行星加入栈

        // 只要栈中有两个元素且满足左正右负，就进行碰撞检查
        while (top > 1 && stack[top - 2] > 0 && stack[top - 1] < 0) {
            int a = stack[top - 1];   // 右侧（绝对值）
            int b = stack[top - 2];   // 左侧
            if (abs(a) > b) {
                // 右侧绝对值大于左侧，左侧被摧毁
                top--;
                stack[top - 1] = a;
            } else if (abs(a) == b) {
                // 两者都摧毁
                top -= 2;
            } else {
                // 右侧小行星被摧毁
                top--;
            }
        }
    }

    *returnSize = top;
    return stack;
}
