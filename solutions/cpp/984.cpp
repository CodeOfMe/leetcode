// 984. String Without AAA or BBB
#include "common.h"
class Solution {
public:
    string strWithout3a3b(int A, int B) {
        string s;
        while (A || B) {
            if (A >= B) {
                int a = (A >= 2) ? 2 : 1;
                int b = (A - a - B < 1 && B >= 2) ? 2 : (B ? 1 : 0);
                s.append(a, 'a');
                s.append(b, 'b');
                A -= a; B -= b;
            } else {
                int b = (B >= 2) ? 2 : 1;
                int a = (B - b - A < 1 && A >= 2) ? 2 : (A ? 1 : 0);
                s.append(b, 'b');
                s.append(a, 'a');
                A -= a; B -= b;
            }
        }
        return s;
    }
};
