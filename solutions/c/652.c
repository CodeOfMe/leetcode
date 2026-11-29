// 652. Find Duplicate Subtrees
#include "common.h"

// 子树结构序列化为字符串，相同结构计数；返回出现多次的子树首个根节点
typedef struct {
    char* key;
    int count;
    struct TreeNode* first;
} Entry;

static Entry* entries = NULL;
static int eSize = 0;

// 把子树序列化为 "val,left,right" 并登记，返回其字符串
static char* serialize(struct TreeNode* root) {
    if (!root) {
        char* s = (char*)malloc(5);
        strcpy(s, "null");
        return s;
    }
    char* ls = serialize(root->left);
    char* rs = serialize(root->right);
    int need = 64 + (int)strlen(ls) + (int)strlen(rs);
    char* s = (char*)malloc(need);
    snprintf(s, need, "%d,%s,%s", root->val, ls, rs);
    free(ls); free(rs);

    // 在 entries 中查找或新增
    for (int i = 0; i < eSize; i++) {
        if (strcmp(entries[i].key, s) == 0) {
            entries[i].count++;
            free(s);
            return entries[i].key;
        }
    }
    entries = (Entry*)realloc(entries, sizeof(Entry) * (eSize + 1));
    entries[eSize].key = s;
    entries[eSize].count = 1;
    entries[eSize].first = root;
    eSize++;
    return s;
}

struct TreeNode** findDuplicateSubtrees(struct TreeNode* root, int* returnSize) {
    entries = NULL; eSize = 0;
    serialize(root);

    struct TreeNode** res = NULL;
    int cnt = 0;
    for (int i = 0; i < eSize; i++) {
        if (entries[i].count > 1) {
            res = (struct TreeNode**)realloc(res, sizeof(struct TreeNode*) * (cnt + 1));
            res[cnt++] = entries[i].first;
        }
        free(entries[i].key);
    }
    free(entries);
    entries = NULL; eSize = 0;
    *returnSize = cnt;
    return res;
}
