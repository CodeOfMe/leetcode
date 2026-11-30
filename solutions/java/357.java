// 357. 统计各位数字都不同的数字个数
import java.util.*;

class Solution {
    // 用预计算数组直接返回，避免重复计算
    public int countNumbersWithUniqueDigits(int n) {
        int[] uniqueDigitCounts = {1, 10, 91, 739, 5275, 32491, 168571, 712891, 2345851, 5611771, 8877691};
        return uniqueDigitCounts[n % 11];
    }
}
