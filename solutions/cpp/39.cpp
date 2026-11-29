// 39. Combination Sum
#include "common.h"
class Solution {
public:
    // 迭代栈：每个状态记录 (当前和, 当前组合, 起始下标)，忠实还原 Python 的栈解法
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        int n = (int)candidates.size();
        // 栈元素：(sum, tmp_list, right_index)
        vector<tuple<int, vector<int>, int>> stack;
        stack.push_back({0, {}, 0});

        while (!stack.empty()) {
            auto [sum_val, tmp_list, right_index] = stack.back();
            stack.pop_back();

            for (int i = right_index; i < n; i++) {
                if (sum_val + candidates[i] < target) {
                    auto nt = tmp_list;
                    nt.push_back(candidates[i]);
                    stack.push_back({sum_val + candidates[i], nt, i});
                } else if (sum_val + candidates[i] == target) {
                    auto sol = tmp_list;
                    sol.push_back(candidates[i]);
                    result.push_back(sol);
                }
            }
        }
        return result;
    }
};
