// 355. Twitter
#include "common.h"

#define MAXT 20000
#define MAXU 101

typedef struct {
    int user;      // 发布者
    long order;    // 全局递减序号，越小越新
    int tweetId;
} Tweet;

typedef struct {
    Tweet tweets[MAXT];   // 所有推文，按发布时间追加
    int tcount;
    long order;           // 递减序号计数器
    char following[MAXU][MAXU];  // following[a][b]: a 关注 b
} Twitter;

static int tweet_cmp(const void* a, const void* b) {
    const Tweet* x = (const Tweet*)a;
    const Tweet* y = (const Tweet*)b;
    if (x->order < y->order) return -1;
    if (x->order > y->order) return 1;
    return 0;
}

Twitter* twitterCreate() {
    Twitter* obj = (Twitter*)malloc(sizeof(Twitter));
    obj->tcount = 0;
    obj->order = 0;
    memset(obj->following, 0, sizeof(obj->following));
    return obj;
}

void twitterPostTweet(Twitter* obj, int userId, int tweetId) {
    // 追加一条推文并更新序号
    obj->tweets[obj->tcount].user = userId;
    obj->tweets[obj->tcount].order = obj->order;
    obj->tweets[obj->tcount].tweetId = tweetId;
    obj->tcount++;
    obj->order -= 1;
}

int* twitterGetNewsFeed(Twitter* obj, int userId, int* returnSize) {
    // 收集本人及所关注者的推文
    Tweet* buf = (Tweet*)malloc(sizeof(Tweet) * (obj->tcount + 1));
    int n = 0;
    for (int i = 0; i < obj->tcount; i++) {
        Tweet* t = &obj->tweets[i];
        if (t->user == userId || obj->following[userId][t->user]) {
            buf[n++] = *t;
        }
    }
    // 按序号升序（最新在前），取前 10 条
    qsort(buf, n, sizeof(Tweet), tweet_cmp);
    int take = n < 10 ? n : 10;
    int* res = (int*)malloc(sizeof(int) * (take + 1));
    for (int i = 0; i < take; i++) res[i] = buf[i].tweetId;
    *returnSize = take;
    free(buf);
    return res;
}

void twitterFollow(Twitter* obj, int followerId, int followeeId) {
    obj->following[followerId][followeeId] = 1;
}

void twitterUnfollow(Twitter* obj, int followerId, int followeeId) {
    obj->following[followerId][followeeId] = 0;
}

void twitterFree(Twitter* obj) {
    free(obj);
}
