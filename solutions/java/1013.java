// 1013. Partition Array Into Three Parts With Equal Sum
class Solution {
    public boolean canThreePartsEqualSum(int[] A) {
        int total = 0;
        for (int a : A) total += a;
        // 对齐 Python 的 floor 整除 //
        int tar = total / 3;
        if (total % 3 != 0 && total < 0) tar -= 1;
        int sm = 0, cnt = 0;
        for (int a : A) {
            sm += a;
            if (sm == tar) {
                sm = 0;
                cnt += 1;
            }
        }
        return cnt == 3;
    }
}
