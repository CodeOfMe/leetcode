// 297. Serialize and Deserialize Binary Tree
#include "common.h"

// 层序 BFS，遇空节点写 "null#"，否则写 "val#"，保持与 Python 相同的串格式。
char* serialize(struct TreeNode* root) {
    int cap = 1024, len = 0;
    char* s = (char*)malloc(cap);
    s[0] = 0;
    if (!root) return s;

    int qcap = 1024, qh = 0, qt = 0;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * qcap);
    q[qt++] = root;
    char buf[32];
    while (qh < qt) {
        struct TreeNode* node = q[qh++];
        if (len + 32 > cap) { cap *= 2; s = (char*)realloc(s, cap); }
        if (!node) {
            strcpy(s + len, "null#");
            len += 5;
        } else {
            int k = sprintf(buf, "%d#", node->val);
            strcpy(s + len, buf);
            len += k;
            if (qt + 2 > qcap) { qcap *= 2; q = (struct TreeNode**)realloc(q, sizeof(struct TreeNode*) * qcap); }
            q[qt++] = node->left;
            q[qt++] = node->right;
        }
    }
    free(q);
    return s;
}

struct TreeNode* deserialize(char* data) {
    if (!data || data[0] == 0) return NULL;

    // 按 '#' 切分，复制一份避免破坏入参
    int n = strlen(data);
    char* cp = (char*)malloc(n + 1);
    strcpy(cp, data);
    char** tok = (char**)malloc(sizeof(char*) * (n + 2));
    int tn = 0;
    tok[tn++] = cp;
    for (int i = 0; i < n; i++) {
        if (cp[i] == '#') {
            cp[i] = 0;
            tok[tn++] = cp + i + 1;
        }
    }

    int p = 0;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = atoi(tok[p++]);
    root->left = root->right = NULL;

    int qcap = 1024, qh = 0, qt = 0;
    struct TreeNode** q = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * qcap);
    q[qt++] = root;
    while (qh < qt) {
        struct TreeNode* node = q[qh++];
        char* l = tok[p++];
        char* r = tok[p++];
        if (l && strcmp(l, "null") != 0 && l[0] != 0) {
            struct TreeNode* nl = (struct TreeNode*)malloc(sizeof(struct TreeNode));
            nl->val = atoi(l); nl->left = nl->right = NULL;
            node->left = nl;
            if (qt + 1 > qcap) { qcap *= 2; q = (struct TreeNode**)realloc(q, sizeof(struct TreeNode*) * qcap); }
            q[qt++] = nl;
        }
        if (r && strcmp(r, "null") != 0 && r[0] != 0) {
            struct TreeNode* nr = (struct TreeNode*)malloc(sizeof(struct TreeNode));
            nr->val = atoi(r); nr->left = nr->right = NULL;
            node->right = nr;
            if (qt + 1 > qcap) { qcap *= 2; q = (struct TreeNode**)realloc(q, sizeof(struct TreeNode*) * qcap); }
            q[qt++] = nr;
        }
    }
    free(q); free(tok); free(cp);
    return root;
}
