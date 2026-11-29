// 126. Word Ladder II
#include "common.h"

class Solution {
public:
    // 逐层 BFS 扩展路径：layer 记录每个单词对应的所有到达路径，
    // 整层访问完后把该层单词从词表移除，保证只产生最短路径。
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());
        vector<vector<string>> res;
        if (!words.count(endWord)) return res;

        // layer: 当前层单词 -> 到达该单词的所有路径
        unordered_map<string, vector<vector<string>>> layer;
        layer[beginWord] = {{beginWord}};

        while (!layer.empty()) {
            unordered_map<string, vector<vector<string>>> newlayer;
            for (auto& [w, paths] : layer) {
                if (w == endWord) {
                    for (auto& p : paths) res.push_back(p);
                    continue;
                }
                for (size_t i = 0; i < w.size(); i++) {
                    string neww = w;
                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == neww[i]) continue;
                        neww[i] = c;
                        if (words.count(neww)) {
                            for (auto& p : paths) {
                                vector<string> np = p;
                                np.push_back(neww);
                                newlayer[neww].push_back(np);
                            }
                        }
                    }
                }
            }
            // 移除已访问的单词
            for (auto& [w, _] : newlayer) words.erase(w);
            layer = move(newlayer);
        }
        return res;
    }
};
