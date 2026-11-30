// 677. Map Sum Pairs
#include "common.h"

// 用一个哈希表保存 key->val；sum 时遍历所有 key 比较前缀。
class MapSum {
public:
    unordered_map<string, int> dic;

    MapSum() {}

    void insert(string key, int val) {
        dic[key] = val;
    }

    int sum(string prefix) {
        int sm = 0;
        for (auto& [k, v] : dic) {
            if (k.size() >= prefix.size() && k.compare(0, prefix.size(), prefix) == 0)
                sm += v;
        }
        return sm;
    }
};
