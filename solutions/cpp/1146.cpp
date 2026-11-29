// 1146. Snapshot Array
#include "common.h"
class SnapshotArray {
public:
    int s;                       // 当前快照序列号
    vector<vector<pair<int,int>>> arr; // 每个位置一串 (时间戳, 值)

    SnapshotArray(int length) {
        s = 0;
        arr.assign(length, {{0, 0}}); // 每个位置初始 [0,0]
    }

    void set(int index, int val) {
        if (s == arr[index].back().first) arr[index].back().second = val; // 同时间戳则更新
        else arr[index].push_back({s, val});
    }

    int snap() {
        s += 1;
        return s - 1;
    }

    int get(int index, int snap_id) {
        auto& v = arr[index];
        // bisect_left(v, snap_id)：第一个时间戳 >= snap_id 的位置
        int lo = 0, hi = (int)v.size();
        while (lo < hi) { int m = (lo + hi) / 2; if (v[m].first < snap_id) lo = m + 1; else hi = m; }
        int i = lo;
        if (i < (int)v.size() && v[i].first > snap_id) i -= 1; // 实际值在前一个位置
        return v[i].second;
    }
};
