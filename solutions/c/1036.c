// 1036. Escape a Large Maze
#include "common.h"

// 与 Python 一致：把坐标 (i, j) 打包成一个 64 位整数当哈希键，i * 1000000 + j
// （坐标不超过 10^6，所以不会撞键）。
static unsigned long long key2(int i, int j) {
    return (unsigned long long)i * 1000000ULL + (unsigned long long)j;
}

// 开放寻址的 u64 集合（用 used 标记槽位占用，这样 0 也是普通键）
typedef struct {
    unsigned long long* keys;
    unsigned char* used;
    int mask;
    int count;
} U64Set;

static unsigned long long us_hash(unsigned long long x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL; x ^= x >> 33;
    return x;
}

static void us_init(U64Set* h, int need) {
    int cap = 16;
    while (cap < need) cap <<= 1;
    h->keys = (unsigned long long*)calloc((size_t)cap, sizeof(unsigned long long));
    h->used = (unsigned char*)calloc((size_t)cap, 1);
    h->mask = cap - 1;
    h->count = 0;
}

static void us_free(U64Set* h) {
    free(h->keys);
    free(h->used);
}

static int us_has(const U64Set* h, unsigned long long k) {
    int idx = (int)(us_hash(k) & (unsigned long long)h->mask);
    while (h->used[idx]) {
        if (h->keys[idx] == k) return 1;
        idx = (idx + 1) & h->mask;
    }
    return 0;
}

static void us_add(U64Set* h, unsigned long long k) {
    int idx = (int)(us_hash(k) & (unsigned long long)h->mask);
    while (h->used[idx]) {
        if (h->keys[idx] == k) return;
        idx = (idx + 1) & h->mask;
    }
    h->used[idx] = 1;
    h->keys[idx] = k;
    h->count++;
}

// check：从 (si,sj) 出发的分层 BFS，最多扩展 nblk 层（nblk = 去重后的 blocked 数量）。
// 只要某一层里碰到 end 就返回 true；层数耗尽或队列空了没碰到就返回 false。
// 直觉：blocked 至多围出这么大盘，能跑满 nblk 层就说明没被困住。
//
// 注意（忠实移植 Python 原题解的结果）：Python 的 check 用 while...else 写法，
// 层数跑满 while 被 break 时函数返回 None（假值），并没有按 LeetCode 官方解法那样
// 再 return True。所以「没被围住」的那一类用例（例如官方示例 3）会判成 false。
// 这里逐句照搬，行为与 python3/1036.py 完全一致；若要拿到 LeetCode 的 AC 语义，
// 需要把下面 break 之后的路径改成返回 true。
static bool check(const U64Set* blocked, int nblk, int si, int sj, int ti, int tj) {
    int cap = 1024;
    unsigned long long* q =
        (unsigned long long*)malloc(sizeof(unsigned long long) * (size_t)cap);
    int head = 0, tail = 0;
    q[tail++] = key2(si, sj);

    // 跑满 nblk 层最多铺开约 2*nblk^2 个格子，按此预留哈希表容量
    U64Set vis;
    us_init(&vis, (2 * nblk * nblk + 4 * nblk + 16) * 2);

    int level = 0;
    bool hit = false;
    while (head < tail) {
        int layerEnd = tail; // 本层只处理到这里
        for (; head < layerEnd; head++) {
            unsigned long long cur = q[head];
            int i = (int)(cur / 1000000ULL);
            int j = (int)(cur % 1000000ULL);
            if (i == ti && j == tj) {
                hit = true;
                goto done;
            }
            for (int d = 0; d < 4; d++) {
                int x = i + (d == 0 ? 1 : (d == 1 ? -1 : 0));
                int y = j + (d == 2 ? 1 : (d == 3 ? -1 : 0));
                if (x < 0 || x >= 1000000 || y < 0 || y >= 1000000) continue;
                unsigned long long k = key2(x, y);
                if (us_has(&vis, k) || us_has(blocked, k)) continue;
                us_add(&vis, k);
                if (tail == cap) {
                    cap *= 2;
                    q = (unsigned long long*)realloc(q, sizeof(unsigned long long) * (size_t)cap);
                }
                q[tail++] = k;
            }
        }
        level += 1;
        if (level == nblk) break; // 层数到达 blocked 数量，提前终止
    }
done:
    free(q);
    us_free(&vis);
    return hit;
}

bool isEscapePossible(int** blocked, int blockedSize, int* blockedColSize,
                      int* source, int sourceSize, int* target, int targetSize) {
    (void)blockedColSize;
    (void)sourceSize;
    (void)targetSize;
    if (blockedSize == 0) return true; // 没有被阻塞的格子，直接可达

    U64Set bset;
    us_init(&bset, blockedSize * 2 + 16);
    for (int i = 0; i < blockedSize; i++) {
        us_add(&bset, key2(blocked[i][0], blocked[i][1]));
    }
    int nblk = bset.count; // 对应 Python 的 len(blocked)（已去重）

    bool res = check(&bset, nblk, source[0], source[1], target[0], target[1])
            && check(&bset, nblk, target[0], target[1], source[0], source[1]);
    us_free(&bset);
    return res;
}
