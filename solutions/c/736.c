// 736. Parse Lisp Expression
#include "common.h"

// 作用域：简单的字符串键值映射表（对应 Python 的 dict）
typedef struct {
    char** keys;
    char** vals;
    int n, cap;
} Scope;

// 字符串列表（对应 items 栈中每个元素）
typedef struct {
    char** data;
    int n, cap;
} StrList;

static char* dupstr(const char* s) {
    int l = (int)strlen(s) + 1;
    char* p = (char*)malloc(l);
    memcpy(p, s, l);
    return p;
}

static void sl_push(StrList* l, char* s) {
    if (l->n == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 8;
        l->data = (char**)realloc(l->data, sizeof(char*) * l->cap);
    }
    l->data[l->n++] = s;
}

static void scope_put(Scope* sc, const char* k, char* v) {
    for (int i = 0; i < sc->n; i++) {
        if (strcmp(sc->keys[i], k) == 0) { sc->vals[i] = v; return; }
    }
    if (sc->n == sc->cap) {
        sc->cap = sc->cap ? sc->cap * 2 : 8;
        sc->keys = (char**)realloc(sc->keys, sizeof(char*) * sc->cap);
        sc->vals = (char**)realloc(sc->vals, sizeof(char*) * sc->cap);
    }
    sc->keys[sc->n] = dupstr(k);
    sc->vals[sc->n] = v;
    sc->n++;
}

static bool scope_has(Scope* sc, const char* k) {
    for (int i = 0; i < sc->n; i++) if (strcmp(sc->keys[i], k) == 0) return true;
    return false;
}

static char* scope_get(Scope* sc, const char* k) {
    for (int i = 0; i < sc->n; i++) if (strcmp(sc->keys[i], k) == 0) return sc->vals[i];
    return NULL;
}

// 判断字符串去掉前导 '-' 后是否全为数字（对应 item.lstrip("-").isdigit()）
static bool is_number(const char* s) {
    while (*s == '-') s++;
    if (*s == '\0') return false;
    while (*s) { if (*s < '0' || *s > '9') return false; s++; }
    return true;
}

int evaluate(char* expression) {
    // 初始化作用域栈和表达式项列表，根节点默认为 "root"
    Scope scopes[64]; int sctop = 0;
    for (int i = 0; i < 64; i++) { scopes[i].keys = NULL; scopes[i].vals = NULL; scopes[i].n = 0; scopes[i].cap = 0; }

    StrList items[64]; int ittop = 0;
    for (int i = 0; i < 64; i++) { items[i].data = NULL; items[i].n = 0; items[i].cap = 0; }
    sl_push(&items[0], dupstr("root"));

    // 预处理：把 ')' 前后分开成独立 token，然后按空白切分
    int len = (int)strlen(expression);
    char* expr = (char*)malloc(2 * len + 1);
    int el = 0;
    for (int i = 0; i < len; i++) {
        if (expression[i] == ')') { expr[el++] = ' '; expr[el++] = ')'; }
        else expr[el++] = expression[i];
    }
    expr[el] = '\0';

    // 逐个 token 处理（用 strtok 按空白切分，等价于 split()）
    char* item;
    char* saveptr = NULL;
    for (item = strtok_r(expr, " \t\n", &saveptr); item != NULL; item = strtok_r(NULL, " \t\n", &saveptr)) {
        if (item[0] == '(') {
            // 遇到新的表达式块，添加新项并判断当前操作类型
            sl_push(&items[++ittop], dupstr(item + 1));
            if (strcmp(item + 1, "let") == 0) {
                // 新建作用域，复制上一个作用域
                scopes[++sctop].n = 0;
                for (int i = 0; i < scopes[sctop - 1].n; i++)
                    scope_put(&scopes[sctop], scopes[sctop - 1].keys[i], scopes[sctop - 1].vals[i]);
            }
            continue;
        } else if (strcmp(item, ")") == 0) {
            // 结束一个表达式块，根据类型计算或返回结果
            StrList* top = &items[ittop];
            if (strcmp(top->data[0], "add") == 0) {
                int v = atoi(top->data[1]) + atoi(top->data[top->n - 1]);
                char buf[16]; snprintf(buf, sizeof buf, "%d", v);
                item = dupstr(buf);
            } else if (strcmp(top->data[0], "mult") == 0) {
                int v = atoi(top->data[1]) * atoi(top->data[top->n - 1]);
                char buf[16]; snprintf(buf, sizeof buf, "%d", v);
                item = dupstr(buf);
            } else {
                char* it = top->data[top->n - 1];
                if (scope_has(&scopes[sctop], it)) it = scope_get(&scopes[sctop], it);
                item = dupstr(it);
                sctop--;  // 弹出作用域
            }
            ittop--;  // 弹出项
        }

        // 判断当前项是否在作用域中，按情况做值替换
        if (scope_has(&scopes[sctop], item) &&
            (strcmp(items[ittop].data[0], "let") != 0 || items[ittop].n % 2 == 0)) {
            item = scope_get(&scopes[sctop], item);
        }

        // 处理 "let" 表达式，记录变量名和对应值
        if (strcmp(items[ittop].data[0], "let") == 0 && is_number(item)) {
            StrList* top = &items[ittop];
            scope_put(&scopes[sctop], top->data[top->n - 1], item);
        }

        // 将当前项添加到当前操作的末尾
        sl_push(&items[ittop], dupstr(item));
    }

    // 返回最终结果
    int result = atoi(items[0].data[items[0].n - 1]);
    free(expr);
    return result;
}
