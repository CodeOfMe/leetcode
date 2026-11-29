// 990. Satisfiability of Equality Equations
#include "common.h"

static int parent[26];

// 带路径压缩的并查集 find
static int find(int c) {
    int idx = c - 'a';
    if (parent[idx] != c) parent[idx] = find(parent[idx]);
    return parent[idx];
}

bool equationsPossible(char** equations, int equationsSize) {
    for (int i = 0; i < 26; i++) parent[i] = 'a' + i;
    // 先合并等号约束
    for (int i = 0; i < equationsSize; i++) {
        char* eq = equations[i];
        if (eq[1] == '=') {
            int rx = find(eq[0]), ry = find(eq[strlen(eq) - 1]);
            parent[rx - 'a'] = ry;
        }
    }
    // 再检查非等号约束
    for (int i = 0; i < equationsSize; i++) {
        char* eq = equations[i];
        if (eq[1] == '!') {
            if (find(eq[0]) == find(eq[strlen(eq) - 1])) return false;
        }
    }
    return true;
}
