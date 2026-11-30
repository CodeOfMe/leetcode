// 321. Create Maximum Number
#include "common.h"

class Solution {
    // 比较 a[i:] 与 b[j:] 的字典序，返回 >=0 表示 a[i:] >= b[j:]
    int lexCmp(const vector<int>& a, size_t i, const vector<int>& b, size_t j) {
        while (i < a.size() && j < b.size()) {
            if (a[i] > b[j]) return 1;
            if (a[i] < b[j]) return -1;
            i++; j++;
        }
        if (i < a.size()) return 1; // 前缀相同，更长者更大
        if (j < b.size()) return -1;
        return 0;
    }

    // 从 arr 贪心选出长度为 l 的最大字典序子序列
    vector<int> makeArr(const vector<int>& arr, int l) {
        int n = (int)arr.size();
        vector<int> res;
        int i = 0;
        for (int r = l - 1; r >= 0; r--) {
            int end = n - r; // 搜索窗口 [i, end)，保证后面还够选 r 个
            int best = i;
            for (int j = i + 1; j < end; j++) {
                if (arr[j] > arr[best]) best = j; // 严格 > 保证并列时取最左
            }
            res.push_back(arr[best]);
            i = best + 1;
        }
        return res;
    }

    // 合并两个数组，使结果字典序最大
    vector<int> mergeArr(const vector<int>& a, const vector<int>& b) {
        vector<int> res;
        size_t i = 0, j = 0;
        while (i < a.size() && j < b.size()) {
            if (lexCmp(a, i, b, j) >= 0) res.push_back(a[i++]);
            else res.push_back(b[j++]);
        }
        while (i < a.size()) res.push_back(a[i++]);
        while (j < b.size()) res.push_back(b[j++]);
        return res;
    }

public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<int> best;
        bool has = false;
        // 枚举从 nums1 取 m 个、从 nums2 取 k-m 个的所有组合
        for (int m = 0; m <= k; m++) {
            if (m > (int)nums1.size() || k - m > (int)nums2.size()) continue;
            vector<int> a1 = makeArr(nums1, m);
            vector<int> a2 = makeArr(nums2, k - m);
            vector<int> merged = mergeArr(a1, a2);
            if (!has || lexCmp(merged, 0, best, 0) > 0) { best = merged; has = true; }
        }
        return best;
    }
};
