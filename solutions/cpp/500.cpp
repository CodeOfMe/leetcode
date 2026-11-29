// 500. Keyboard Row
#include "common.h"
class Solution {
public:
    vector<string> findWords(vector<string>& words) {
        // 三行集合，判定单词小写后是否全落同一行。
        vector<unordered_set<char>> rows = {
            {'q','w','e','r','t','y','u','i','o','p'},
            {'a','s','d','f','g','h','j','k','l'},
            {'z','x','c','v','b','n','m'}
        };
        vector<string> res;
        for (string& w : words) {
            string low = w;
            for (char& c : low) c = tolower((unsigned char)c);
            unordered_set<char> s(low.begin(), low.end());
            for (auto& row : rows) {
                bool ok = true;
                for (char c : s) if (!row.count(c)) { ok = false; break; }
                if (ok) { res.push_back(w); break; }
            }
        }
        return res;
    }
};
