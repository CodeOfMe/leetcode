// 127. Word Ladder
#include "common.h"

class Solution {
public:
    // 逐层 BFS 求最短转换序列长度：每层尝试所有单字母替换，
    // 命中 endWord 时返回路径长度；整层访问后从词表移除已见单词。
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());
        if (!words.count(endWord)) return 0;

        unordered_set<string> layer{beginWord};
        int len = 1;
        while (!layer.empty()) {
            len++;
            unordered_set<string> newlayer;
            for (auto& w : layer) {
                for (size_t i = 0; i < w.size(); i++) {
                    string neww = w;
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == neww[i]) continue;
                        neww[i] = c;
                        if (neww == endWord) return len;
                        if (words.count(neww)) newlayer.insert(neww);
                    }
                }
            }
            // 移除已访问的单词
            for (auto& w : newlayer) words.erase(w);
            layer = move(newlayer);
        }
        return 0;
    }
};
