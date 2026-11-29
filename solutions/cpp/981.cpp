// 981. Time Based Key-Value Store
#include "common.h"

// 每个 key 对应两个平行数组：times 存递增时间戳，values 存对应值。
// get 用二分（upper_bound）定位最后一个 <= timestamp 的值。
class TimeMap {
    unordered_map<string, vector<int>> times;
    unordered_map<string, vector<string>> values;
public:
    TimeMap() {}

    void set(string key, string value, int timestamp) {
        times[key].push_back(timestamp);
        values[key].push_back(value);
    }

    string get(string key, int timestamp) {
        auto it = times.find(key);
        if (it == times.end()) return "";
        // 找第一个 > timestamp 的位置，前一个即 <= timestamp
        auto pos = upper_bound(it->second.begin(), it->second.end(), timestamp);
        int i = (int)(pos - it->second.begin());
        return i > 0 ? values[key][i - 1] : "";
    }
};
