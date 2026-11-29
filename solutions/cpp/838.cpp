// 838. Push Dominoes
#include "common.h"
class Solution {
public:
    string pushDominoes(string dominoes) {
        int n = (int)dominoes.size();
        // l[i]: 到右侧最近 L 的距离（中间无 R）；r[i]: 到左侧最近 R 的距离
        vector<int> l(n, -1), r(n, -1);
        int pre_r = -1;
        for (int i = 0; i < n; i++) {
            if (dominoes[i] == '.' && pre_r != -1) r[i] = i - pre_r;
            else if (dominoes[i] == 'R') pre_r = i;
            else if (dominoes[i] == 'L') pre_r = -1;
        }
        int pre_l = -1;
        for (int i = n - 1; i >= 0; i--) {
            if (dominoes[i] == '.' && pre_l != -1) l[i] = pre_l - i;
            else if (dominoes[i] == 'L') pre_l = i;
            else if (dominoes[i] == 'R') pre_l = -1;
        }
        string res;
        for (int i = 0; i < n; i++) {
            if (dominoes[i] == 'L' || dominoes[i] == 'R') res += dominoes[i];
            else if (l[i] != -1 && r[i] != -1) {
                if (l[i] < r[i]) res += 'L';
                else if (r[i] < l[i]) res += 'R';
                else res += '.';
            } else if (l[i] != -1) res += 'L';
            else if (r[i] != -1) res += 'R';
            else res += '.';
        }
        return res;
    }
};
