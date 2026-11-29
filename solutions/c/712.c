// 712. Minimum ASCII Delete Sum for Two Strings
#include "common.h"

int minimumDeleteSum(char* s1, char* s2) {
    int l1 = strlen(s1) + 1, l2 = strlen(s2) + 1;
    int* d = (int*)calloc(l1 * l2, sizeof(int));
    #define DP(i, j) d[(i) * l2 + (j)]
    for (int i = 1; i < l1; i++) {
        for (int j = 1; j < l2; j++) {
            int c1 = (unsigned char)s1[i - 1], c2 = (unsigned char)s2[j - 1];
            if (s1[i - 1] == s2[j - 1]) {
                DP(i, j) = DP(i - 1, j - 1);
            } else {
                int a = DP(i - 1, j) + c1;
                int b = DP(i, j - 1) + c2;
                int c = DP(i - 1, j - 1) + c1 + c2;
                int m = a < b ? a : b;
                DP(i, j) = m < c ? m : c;
            }
        }
    }
    int ans = DP(l1 - 1, l2 - 1);
    #undef DP
    free(d);
    return ans;
}
