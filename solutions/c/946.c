// 946. Validate Stack Sequences
#include "common.h"

// 用辅助数组 arr 模拟栈，i 跟踪 popped 当前待匹配元素。
// 每次压入后，若栈顶等于 popped[i] 就出栈并 i++。
// 最后检查 arr 剩余元素能否逆序匹配 popped 的剩余部分。
bool validateStackSequences(int* pushed, int pushedSize, int* popped, int poppedSize) {
    int* arr = (int*)malloc(sizeof(int) * pushedSize);
    int top = 0, i = 0;
    for (int p = 0; p < pushedSize; p++) {
        arr[top++] = pushed[p];
        while (top > 0 && arr[top - 1] == popped[i]) { i++; top--; }
    }
    // 检查 arr 剩余元素是否逆序匹配 popped[i:]
    bool ok = true;
    int rem = poppedSize - i;
    if (rem != top) ok = false;
    else {
        for (int k = 0; k < top; k++) {
            if (arr[k] != popped[i + (top - 1 - k)]) { ok = false; break; }
        }
    }
    free(arr);
    return ok;
}
