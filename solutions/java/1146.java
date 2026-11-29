// 1146. Snapshot Array
import java.util.*;
class SnapshotArray {
    int s;                              // 当前快照序列号
    List<int[]>[] arr;                  // 每个位置一串 (时间戳, 值)

    @SuppressWarnings("unchecked")
    public SnapshotArray(int length) {
        s = 0;
        arr = new List[length];
        for (int i = 0; i < length; i++) {
            arr[i] = new ArrayList<>();
            arr[i].add(new int[]{0, 0}); // 初始 [0,0]
        }
    }

    public void set(int index, int val) {
        List<int[]> c = arr[index];
        if (s == c.get(c.size() - 1)[0]) c.get(c.size() - 1)[1] = val; // 同时间戳则更新
        else c.add(new int[]{s, val});
    }

    public int snap() {
        s += 1;
        return s - 1;
    }

    public int get(int index, int snap_id) {
        List<int[]> c = arr[index];
        // bisect_left(c, snap_id)：第一个时间戳 >= snap_id 的位置
        int lo = 0, hi = c.size();
        while (lo < hi) {
            int m = (lo + hi) / 2;
            if (c.get(m)[0] < snap_id) lo = m + 1; else hi = m;
        }
        int i = lo;
        if (i < c.size() && c.get(i)[0] > snap_id) i -= 1; // 实际值在前一个位置
        return c.get(i)[1];
    }
}
