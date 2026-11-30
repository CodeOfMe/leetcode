// 970. Powerful Integers
#include "common.h"
class Solution {
public:
    vector<int> powerfulIntegers(int x, int y, int bound) {
        set<int> res;
        for (long long px = 1; px <= bound; px *= x) {
            for (long long py = 1; px + py <= bound; py *= y) {
                res.insert((int)(px + py));
                if (y == 1) break;
            }
            if (x == 1) break;
        }
        return vector<int>(res.begin(), res.end());
    }
};
