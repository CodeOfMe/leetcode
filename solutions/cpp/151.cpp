// 151. Reverse Words in a String
#include "common.h"
#include <sstream>

class Solution {
public:
    // 按空白分割为单词，反转顺序，再以单空格拼接
    string reverseWords(string s) {
        vector<string> words;
        istringstream iss(s);
        string w;
        while (iss >> w) words.push_back(w);
        reverse(words.begin(), words.end());
        string res;
        for (size_t i = 0; i < words.size(); i++) {
            if (i) res += " ";
            res += words[i];
        }
        return res;
    }
};
