// 449. Serialize and Deserialize BST
#include "common.h"

// 前序遍历序列化，用空格分隔；BST 的前序序列可唯一重建。
static void ser(struct TreeNode* r, char** out, int* len, int* cap) {
    if (!r) return;
    char buf[16];
    int k = sprintf(buf, "%d ", r->val);
    if (*len + k + 1 > *cap) { while (*len + k + 1 > *cap) *cap *= 2; *out = (char*)realloc(*out, *cap); }
    memcpy(*out + *len, buf, k);
    *len += k;
    ser(r->left, out, len, cap);
    ser(r->right, out, len, cap);
}

char* serialize(struct TreeNode* root) {
    int cap = 64, L = 0;
    char* out = (char*)malloc(cap);
    out[0] = 0;
    ser(root, &out, &L, &cap);
    return out;
}

// 按前序重建，每个节点值需不超过上界 upper
static struct TreeNode* build(int* arr, int n, int* idx, long long upper) {
    if (*idx >= n) return NULL;
    int v = arr[*idx];
    if ((long long)v > upper) return NULL;
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->val = v;
    (*idx)++;
    node->left = build(arr, n, idx, v);
    node->right = build(arr, n, idx, upper);
    return node;
}

struct TreeNode* deserialize(char* data) {
    int cap = 64, n = 0;
    int* arr = (int*)malloc(sizeof(int) * cap);
    int i = 0;
    while (data && data[i]) {
        while (data[i] == ' ' || data[i] == '\0') { if (!data[i]) break; i++; }
        if (!data[i]) break;
        int sign = 1;
        if (data[i] == '-') { sign = -1; i++; }
        int v = 0;
        while (data[i] >= '0' && data[i] <= '9') { v = v * 10 + (data[i] - '0'); i++; }
        if (n == cap) { cap *= 2; arr = (int*)realloc(arr, sizeof(int) * cap); }
        arr[n++] = sign * v;
    }
    int idx = 0;
    struct TreeNode* root = build(arr, n, &idx, LLONG_MAX);
    free(arr);
    return root;
}
