// 969. Pancake Sorting
#include "common.h"
class Solution {
public:
    vector<int> pancakeSort(vector<int>& A) {
        vector<int> res;
        int n = A.size();
        for (int x = n; x > 1; x--) {
            int i = find(A.begin(), A.end(), x) - A.begin();
            res.push_back(i + 1);
            res.push_back(x);
            vector<int> tmp;
            for (int k = n - 1; k > i; k--) tmp.push_back(A[k]); // A[:i:-1]
            for (int k = 0; k < i; k++) tmp.push_back(A[k]);     // A[:i]
            A = tmp;
            n = A.size();
        }
        return res;
    }
};
