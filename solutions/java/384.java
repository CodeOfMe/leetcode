// 384. Shuffle an Array
import java.util.*;
class Solution {
    // arr 用于后续操作，org 保存原始配置
    int[] arr, org;

    public Solution(int[] nums) {
        arr = nums;
        org = nums.clone();
    }

    public int[] reset() { // 恢复到原始配置
        arr = org.clone();
        return arr;
    }

    public int[] shuffle() { // Fisher-Yates 随机打乱
        for (int i = arr.length - 1; i > 0; i--) {
            int j = (int) (Math.random() * (i + 1));
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
        return arr;
    }
}
