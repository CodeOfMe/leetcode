// 972. Equal Rational Numbers
#include "common.h"
class Solution {
public:
    double parse(string s) {
        size_t i = s.find('(');
        if (i != string::npos) {
            string rep = s.substr(i + 1, s.size() - i - 2); // s[i+1:-1]
            string expanded = s.substr(0, i);
            for (int r = 0; r < 20; r++) expanded += rep;   // * 20
            s = expanded;
        }
        return stod(s.substr(0, 20));
    }
    bool isRationalEqual(string s, string t) {
        return parse(s) == parse(t);
    }
};
