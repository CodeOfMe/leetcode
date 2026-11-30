// 946. Validate Stack Sequences
#include "common.h"
class Solution {
public:
    // 用辅助数组 arr 模拟栈，i 跟踪 popped 当前待匹配元素。
    // 每次压入后，若栈顶等于 popped[i] 就出栈并 i++。
    // 最后检查 arr 剩余元素能否逆序匹配 popped 的剩余部分。
    bool validateStackSequences(vector<int>& pushed, vector<int>& popped) {
        vector<int> arr;
        int i = 0;
        for (int num : pushed) {
            arr.push_back(num);
            while (!arr.empty() && arr.back() == popped[i]) { i++; arr.pop_back(); }
        }
        // 检查 arr 剩余元素是否逆序匹配 popped[i:]
        vector<int> rem(popped.begin() + i, popped.end());
        reverse(rem.begin(), rem.end());
        return arr == rem;
    }
};
