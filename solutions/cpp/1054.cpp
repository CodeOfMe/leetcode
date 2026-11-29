// 1054. Distant Barcodes
#include "common.h"

class Solution {
public:
    // Counter 统计频次并按频次升序排（most_common()[::-1]），展开 ref；
    // 偶数下标先从尾部（高频）取，再奇数下标。
    vector<int> rearrangeBarcodes(vector<int>& barcodes) {
        unordered_map<int, int> freq;
        for (int b : barcodes) freq[b]++;
        vector<pair<int, int>> items; // (频次, 值)
        for (auto& kv : freq) items.push_back({kv.second, kv.first});
        sort(items.begin(), items.end()); // 升序，末尾是高频

        vector<int> ref;
        for (auto& it : items)
            for (int t = 0; t < it.first; t++) ref.push_back(it.second);

        int pos = (int)ref.size() - 1;
        for (int i = 0; i < (int)barcodes.size(); i += 2) barcodes[i] = ref[pos--];
        for (int i = 1; i < (int)barcodes.size(); i += 2) barcodes[i] = ref[pos--];
        return barcodes;
    }
};
