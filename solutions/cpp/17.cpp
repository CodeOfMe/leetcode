// 17. Letter Combinations of a Phone Number
#include "common.h"
class Solution {
public:
    // 逐位做笛卡尔积：res 初始为 [""]，每读一个数字把当前结果与各字母拼接
    vector<string> letterCombinations(string digits) {
        unordered_map<char, string> dic = {{'2', "abc"}, {'3', "def"}, {'4', "ghi"}, {'5', "jkl"},
                                           {'6', "mno"}, {'7', "pqrs"}, {'8', "tuv"}, {'9', "wxyz"}};
        vector<string> res = {""};
        for (char dig : digits) {
            vector<string> tmp;
            for (const string& y : res)
                for (char x : dic[dig])
                    tmp.push_back(y + x);
            res = tmp;
        }
        if (digits.empty()) return {};  // 空输入返回空（等价 any(res)）
        return res;
    }
};
