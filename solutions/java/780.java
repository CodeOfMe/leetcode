// 780. Reaching Points
import java.util.*;
class Solution {
    public boolean reachingPoints(int sx, int sy, int tx, int ty) {
        // 当 sx 小于 tx 且 sy 小于 ty 时，通过取模操作逐步缩小 tx 和 ty 的值。
        while (sx < tx && sy < ty) {
            // 通过取余操作更新 tx 和 ty，确保 tx 不小于 sx 且 ty 不小于 sy。
            if (tx > ty) {
                tx %= ty;
            } else {
                ty %= tx;
            }
        }
        // 检查最终的 tx 和 ty 是否满足条件：tx 等于 sx 且 (ty - sy) 能被 sx 整除，
        // 或 ty 等于 sy 且 (tx - sx) 能被 sy 整除。
        return (sx == tx && (ty - sy) % sx == 0) || (sy == ty && (tx - sx) % sy == 0);
    }
}
