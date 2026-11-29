// 676. Implement Magic Dictionary
#include "common.h"
class MagicDictionary {
    // 每个单词每个位置替换成 '_' 作 key，记录该位置出现过的字符集合
    unordered_map<string, int> var;   // key -> bitmask of chars
    static string key(int i, const string& s) {
        return to_string(i) + "#" + s;
    }
public:
    MagicDictionary() {}

    void buildDict(vector<string> dictionary) {
        for (string w : dictionary)
            for (int i = 0; i < (int)w.size(); i++) {
                char save = w[i];
                w[i] = 0;
                var[key(i, w)] |= 1 << (save - 'a');
                w[i] = save;
            }
    }

    bool search(string word) {
        for (int i = 0; i < (int)word.size(); i++) {
            char save = word[i];
            word[i] = 0;
            auto it = var.find(key(i, word));
            if (it != var.end()) {
                int m = it->second & ~(1 << (save - 'a'));  // 存在不同字符即可
                if (m) return true;
            }
            word[i] = save;
        }
        return false;
    }
};
