// 900. RLE Iterator
import java.util.*;
class RLEIterator {
    LinkedList<Integer> it = new LinkedList<>(); // 压缩序列逆序：末尾是第一段的 count
    int last = -1;

    public RLEIterator(int[] A) {
        for (int i = A.length - 1; i >= 0; i--) it.addLast(A[i]);  // A[::-1]
    }

    public int next(int n) {
        while (!it.isEmpty() && it.peekLast() <= n) {
            int count = it.peekLast();
            if (count != 0) last = it.get(it.size() - 2);   // 数量>0 时记录值
            it.pollLast();                                  // pop count
            if (!it.isEmpty()) it.pollLast();               // pop value
        }
        if (n != 0 && !it.isEmpty()) {
            it.set(it.size() - 1, it.peekLast() - n);       // 更新剩余解压次数
            last = it.get(it.size() - 2);
        }
        return it.isEmpty() ? -1 : last;
    }
}
