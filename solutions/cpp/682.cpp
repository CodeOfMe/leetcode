// 682. Baseball Game
#include "common.h"
class Solution {
public:
    // 栈 arr 处理数字与 C/D/+ 操作，最后求和
    int calPoints(vector<string>& ops) {
        vector<int> arr;
        for (string& op : ops) {
            char c0 = op[0];
            if (isdigit(c0)) arr.push_back(stoi(op));
            else if (c0 == '-' && op.size() > 1) arr.push_back(stoi(op));
            else if (c0 == 'C' && !arr.empty()) arr.pop_back();
            else if (c0 == 'D' && !arr.empty()) arr.push_back(arr.back() * 2);
            else if (arr.size() >= 2) arr.push_back(arr[arr.size() - 1] + arr[arr.size() - 2]);
        }
        int total = accumulate(arr.begin(), arr.end(), 0);
        return total;
    }
};
