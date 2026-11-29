// 1238. Circular Permutation in Binary Representation
import java.util.*;
class Solution {
    public List<Integer> circularPermutation(int n, int start) {
        // 通过格雷码公式 i ^ (i >> 1) 再与 start 异或，得到从 start 开始的循环排列
        List<Integer> res = new ArrayList<>();
        for (int i = 0; i < (1 << n); i++) res.add(start ^ i ^ (i >> 1));
        return res;
    }
}
