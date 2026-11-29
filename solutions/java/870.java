// 870. Advantage Shuffle
import java.util.*;
class Solution {
    // 贪心：A 降序视作栈（栈顶最小），B 升序逐个尝试用 A 的更大者压制
    public int[] advantageCount(int[] A, int[] B) {
        Integer[] ao = new Integer[A.length];
        for (int i = 0; i < A.length; i++) ao[i] = A[i];
        Arrays.sort(ao, Collections.reverseOrder()); // A 降序
        Deque<Integer> a = new ArrayDeque<>();
        for (int v : ao) a.addLast(v);                // 末尾是最小

        Deque<Integer> non = new ArrayDeque<>();      // 未分配（废牌）
        int[] res = new int[A.length];
        Arrays.fill(res, -1);

        // B 按 (值, 原下标) 升序处理
        int n = B.length;
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        Arrays.sort(idx, (x, y) -> Integer.compare(B[x], B[y]));

        for (int k = 0; k < n; k++) {
            int i = idx[k], b = B[i];
            // 把 A 中最小的、仍 <= b 的移到废牌
            while (!a.isEmpty() && a.peekLast() <= b) non.addLast(a.pollLast());
            if (!a.isEmpty()) {
                res[i] = a.pollLast(); // 用剩余最小值压制
            } else {
                break; // A 用尽
            }
        }
        // 把废牌填入尚未赋值的位置
        for (int i = 0; i < res.length; i++)
            if (res[i] == -1) res[i] = non.pollLast();
        return res;
    }
}
