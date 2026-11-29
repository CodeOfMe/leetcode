// 412. Fizz Buzz
#include "common.h"

// 按 FizzBuzz 规则生成长度为 n 的字符串数组
char** fizzBuzz(int n, int* returnSize) {
    char** result = (char**)malloc(sizeof(char*) * n);
    for (int i = 1; i <= n; i++) {
        char* s;
        if (i % 3 == 0 && i % 5 == 0) {
            s = (char*)malloc(9); strcpy(s, "FizzBuzz");
        } else if (i % 3 == 0) {
            s = (char*)malloc(5); strcpy(s, "Fizz");
        } else if (i % 5 == 0) {
            s = (char*)malloc(5); strcpy(s, "Buzz");
        } else {
            s = (char*)malloc(12); sprintf(s, "%d", i);
        }
        result[i - 1] = s;
    }
    *returnSize = n;
    return result;
}
