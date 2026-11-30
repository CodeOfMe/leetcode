// 942. DI String Match
#include "common.h"
class Solution {
public:
    vector<int> diStringMatch(string S) {
        int l = 0, r = (int)S.size();
        vector<int> arr;
        for (char s : S) {
            if (s == 'I') arr.push_back(l++);
            else arr.push_back(r--);
        }
        arr.push_back(l);
        return arr;
    }
};
