// 726. Number of Atoms
#include "common.h"
class Solution {
public:
    string countOfAtoms(string formula) {
        // dic 存储元素及个数，coeff 为当前括号系数，stack 缓存系数，i 为数字位权
        unordered_map<string, int> dic;
        long long coeff = 1;
        vector<long long> stack;
        string elem;
        long long cnt = 0, i = 0;

        // 逆向遍历公式
        for (int idx = (int)formula.size() - 1; idx >= 0; idx--) {
            char c = formula[idx];
            if (isdigit(c)) {
                // 数字：按位权累加
                cnt += (c - '0') * (long long)pow(10, i);
                i += 1;
            } else if (c == ')') {
                // 右括号：系数入栈并更新当前系数
                stack.push_back(cnt);
                coeff *= cnt;
                i = cnt = 0;
            } else if (c == '(') {
                // 左括号：弹出栈顶作为除数
                coeff /= stack.back();
                stack.pop_back();
                i = cnt = 0;
            } else if (isupper(c)) {
                // 大写字母：元素名开始，记录之前累积的元素个数
                elem += c;
                string name(elem.rbegin(), elem.rend());
                dic[name] += (int)((cnt == 0 ? 1 : cnt) * coeff);
                elem = "";
                i = cnt = 0;
            } else if (islower(c)) {
                // 小写字母：继续构建元素名
                elem += c;
            }
        }

        // 按字典序输出
        map<string, int> sortedDic(dic.begin(), dic.end());
        string res;
        for (auto& kv : sortedDic) {
            res += kv.first;
            if (kv.second > 1) res += to_string(kv.second);
        }
        return res;
    }
};
