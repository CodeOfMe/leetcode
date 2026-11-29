// 572. Subtree of Another Tree
#include "common.h"

// 判断 t 是否为 s 的子树：把树序列化成带分隔符的字符串，再做子串匹配
typedef struct { char *buf; size_t len, cap; } StrBuf;

static void sb_append(StrBuf *s, const char *t) {
    size_t n = strlen(t);
    if (s->len + n + 1 > s->cap) {
        while (s->len + n + 1 > s->cap) s->cap = s->cap ? s->cap * 2 : 128;
        s->buf = (char*)realloc(s->buf, s->cap);
    }
    memcpy(s->buf + s->len, t, n + 1);
    s->len += n;
}

// 递归生成表示当前树结构的字符串，空节点用 "^" 表示
static void traverse(struct TreeNode *node, StrBuf *out) {
    if (!node) { sb_append(out, "^"); return; }
    char tmp[32];
    sb_append(out, "$");
    snprintf(tmp, sizeof tmp, "%d", node->val);
    sb_append(out, tmp);
    sb_append(out, "?");
    traverse(node->left, out);
    sb_append(out, "@");
    traverse(node->right, out);
}

bool isSubtree(struct TreeNode *s, struct TreeNode *t) {
    StrBuf s_str = {NULL, 0, 0}, t_str = {NULL, 0, 0};
    traverse(s, &s_str);
    traverse(t, &t_str);
    bool ans = strstr(s_str.buf, t_str.buf) != NULL;
    free(s_str.buf);
    free(t_str.buf);
    return ans;
}
