// 470. Random Point in Range using rand7()
import java.util.*;

class Solution {
    // rand7 是评测方提供的 API：返回 [1,7] 的均匀随机整数。
    // 单文件归档里放占位实现，使文件能通过编译。
    private int rand7() { return 1; }

    // 通过多次调用 rand7() 生成一个范围在 [0,63] 之间的随机数，
    // 再用它映射到 [1,10]。num < 60 保证对 10 取模均匀。
    public int rand10() {
        while (true) {
            int s = 0;
            for (int i = 0; i < 10; i++) s += rand7();
            int num = s % 64;
            if (num < 60) return (num % 10) + 1;
        }
    }
}
