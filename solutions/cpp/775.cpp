// 775. Global and Local Inversions
#include "common.h"
class Solution {
public:
    bool isIdealPermutation(vector<int>& A) {
        for (int i = 0; i < (int)A.size(); i++) {
            if (!(i - 1 <= A[i] && A[i] <= i + 1)) return false;
        }
        return true;
    }
};
