// 818. Race Car
#include "common.h"

// BFS 分层搜索：状态是 (位置, 速度)，每层 cnt 加一；
// 每步要么加速 (pos+speed, speed*2)，要么原地反向 (pos, ±1)。
// 位置超出 [-20000, 20000] 的状态直接丢弃。
static long long key(int pos, int speed) {
    // 把 (pos, speed) 无冲突地打包成一个 64 位 key
    return ((long long)pos << 32) ^ (unsigned int)speed;
}

// 简单开放寻址哈希集合
#define HSIZE 131072
static long long hkeys[HSIZE];
static char hused[HSIZE];

static bool hcontains(long long k) {
    unsigned long long uk = (unsigned long long)k;
    unsigned long long p = uk % HSIZE;
    while (hused[p]) {
        if (hkeys[p] == k) return true;
        p = (p + 1) % HSIZE;
    }
    return false;
}
static void hinsert(long long k) {
    unsigned long long uk = (unsigned long long)k;
    unsigned long long p = uk % HSIZE;
    while (hused[p]) p = (p + 1) % HSIZE;
    hused[p] = 1; hkeys[p] = k;
}

int racecar(int target) {
    for (int i = 0; i < HSIZE; i++) hused[i] = 0;

    int *qpos = (int*)malloc(sizeof(int) * 4096);
    int *qspd = (int*)malloc(sizeof(int) * 4096);
    int qsize = 0;
    qpos[qsize] = 0; qspd[qsize] = 1; qsize++;
    hinsert(key(0, 1));
    int cnt = 0;

    while (qsize > 0) {
        int *npos = (int*)malloc(sizeof(int) * 4096);
        int *nspd = (int*)malloc(sizeof(int) * 4096);
        int nsize = 0;
        for (int t = 0; t < qsize; t++) {
            int pos = qpos[t], speed = qspd[t];
            if (pos == target) {
                free(qpos); free(qspd); free(npos); free(nspd);
                return cnt;
            }
            if (pos > 20000 || -20000 > pos) continue;

            int a_pos = pos + speed, a_spd = speed * 2;
            if (!hcontains(key(a_pos, a_spd))) {
                npos[nsize] = a_pos; nspd[nsize] = a_spd; nsize++;
                hinsert(key(a_pos, a_spd));
            }
            if (speed > 0 && !hcontains(key(pos, -1))) {
                npos[nsize] = pos; nspd[nsize] = -1; nsize++;
                hinsert(key(pos, -1));
            } else if (speed < 0 && !hcontains(key(pos, 1))) {
                npos[nsize] = pos; nspd[nsize] = 1; nsize++;
                hinsert(key(pos, 1));
            }
        }
        free(qpos); free(qspd);
        qpos = npos; qspd = nspd; qsize = nsize;
        cnt += 1;
    }
    free(qpos); free(qspd);
    return -1;
}
