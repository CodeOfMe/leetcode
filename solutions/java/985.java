// 985. Sum of Even Numbers After Queries
import java.util.*;
class Solution {
    public int[] sumEvenAfterQueries(int[] A, int[][] queries) {
        int evenSum = 0;
        for (int a : A) if (a % 2 == 0) evenSum += a;
        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int val = queries[i][0], ind = queries[i][1];
            if (A[ind] % 2 == 0) evenSum -= A[ind];
            A[ind] += val;
            if (A[ind] % 2 == 0) evenSum += A[ind];
            res[i] = evenSum;
        }
        return res;
    }
}
