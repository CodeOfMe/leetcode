// 809. Expressive Words
#include "common.h"
class Solution {
public:
    // 先对 S 做游程编码得到 guide，再逐个单词按扩展规则匹配
    int expressiveWords(string S, vector<string>& words) {
        if (S.empty()) return 0;
        vector<pair<char,int>> guide;
        for (int i = 0, j = 0, n = (int)S.size(); i < n; ) {
            while (j + 1 < n && S[j + 1] == S[j]) j++;
            guide.push_back({S[i], j - i + 1});
            i = j = j + 1;
        }
        int res = 0;
        for (string& word : words) {
            int i = 0, j = 0, g = 0, m = (int)word.size();
            while (i < m) {
                while (j + 1 < m && word[j + 1] == word[j]) j++;
                if (guide[g].first != word[i] ||
                    (guide[g].second == 2 && j - i + 1 == 1) ||
                    guide[g].second < j - i + 1) break;
                i = j + 1; j = j + 1; g++;
            }
            if (g == (int)guide.size()) res++;
        }
        return res;
    }
};
