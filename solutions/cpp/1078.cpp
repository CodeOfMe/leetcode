// 1078. Occurrences After Bigram
#include "common.h"
#include <sstream>
class Solution {
public:
    // 查找给定文本中，紧随在特定单词对 (first, second) 之后的第三个单词
    vector<string> findOcurrences(string text, string first, string second) {
        // 将输入文本按空格分割成列表形式
        vector<string> words;
        istringstream ss(text);
        string w;
        while (ss >> w) words.push_back(w);

        // 找到满足 words[i-2]==first 且 words[i-1]==second 的第三词
        vector<string> res;
        for (int i = 2; i < (int)words.size(); i++)
            if (words[i - 1] == second && words[i - 2] == first)
                res.push_back(words[i]);
        return res;
    }
};
