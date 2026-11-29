// 854. K-Similar Strings
#include "common.h"

// 深搜 + 剪枝：每次找到第一个不匹配位置 i，尝试把满足条件的 s[j] 换到 i
typedef struct { int i, cnt; char* s; } Node854;

int kSimilarity(char* s1, char* s2) {
    int n = (int)strlen(s1);

    // 用链表栈避免固定大小溢出
    typedef struct StackNode { Node854 val; struct StackNode* next; } StackNode;
    StackNode* head = NULL;

    // push 辅助宏风格的内联函数
    #define PUSH(ii, cc, ss) do { \
        StackNode* node = (StackNode*)malloc(sizeof(StackNode)); \
        node->val.i = (ii); node->val.cnt = (cc); node->val.s = (ss); \
        node->next = head; head = node; \
    } while (0)

    char* init = (char*)malloc(n + 1);
    strcpy(init, s1);
    PUSH(0, 0, init);

    int k = INT_MAX;
    while (head) {
        StackNode* top = head;
        head = head->next;
        Node854 cur = top->val;
        free(top);

        int i = cur.i, cnt = cur.cnt;
        char* s = cur.s;

        // 找到与 s2 当前位置字符不同的第一个位置 i
        while (i < n && s[i] == s2[i]) i++;
        if (i == n) {
            if (cnt < k) k = cnt;
        } else {
            for (int j = i + 1; j < n; j++) {
                if (s[j] == s2[i] && s[j] != s2[j]) {
                    // 复制一份并交换 s[i], s[j]
                    char* ls = (char*)malloc(n + 1);
                    strcpy(ls, s);
                    char tmp = ls[i]; ls[i] = ls[j]; ls[j] = tmp;
                    PUSH(i + 1, cnt + 1, ls);
                }
            }
        }
        free(s);
    }
    #undef PUSH
    return k;
}
