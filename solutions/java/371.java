// 371. Sum of Two Integers
import java.util.*;
class Solution {
    // 用异或求不进位和、与后左移求进位，循环直到进位为 0。
    // Java 的 int 本身就是 32 位补码，直接模拟即可。
    public int getSum(int a, int b) {
        while (b != 0) {
            int carry = (a & b) << 1; // 进位部分
            a = a ^ b;                // 不进位部分
            b = carry;
        }
        return a;
    }
}
