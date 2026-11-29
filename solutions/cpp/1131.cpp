// 1131. Maximum Absolute Sum of Any Expression
#include "common.h"
class Solution {
public:
    int maxAbsValExpr(vector<int>& arr1, vector<int>& arr2) {
        vector<int> l1, l2, l3, l4; // 四种线性组合
        for (int i = 0; i < (int)arr1.size(); i++) {
            l1.push_back(arr1[i] + arr2[i] + i);
            l2.push_back(arr1[i] - arr2[i] + i);
            l3.push_back(-arr1[i] + arr2[i] + i);
            l4.push_back(-arr1[i] - arr2[i] + i);
        }
        vector<int> res; // 每个组合的 max - min
        res.push_back(*max_element(l1.begin(), l1.end()) - *min_element(l1.begin(), l1.end()));
        res.push_back(*max_element(l2.begin(), l2.end()) - *min_element(l2.begin(), l2.end()));
        res.push_back(*max_element(l3.begin(), l3.end()) - *min_element(l3.begin(), l3.end()));
        res.push_back(*max_element(l4.begin(), l4.end()) - *min_element(l4.begin(), l4.end()));
        return *max_element(res.begin(), res.end());
    }
};
