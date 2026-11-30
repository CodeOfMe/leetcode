// 352. Data Stream as Disjoint Intervals
import java.util.*;

class SummaryRanges {
    // 忠实还原 Python 版：维护排序的 starts/ends（首尾放哨兵对应 ±inf），
    // 外加 used 集合去重。addNum 用二分定位插入位置并按相邻关系合并区间。
    private List<Integer> starts = new ArrayList<>();
    private List<Integer> ends = new ArrayList<>();
    private Set<Integer> used = new HashSet<>();

    public SummaryRanges() {
        starts.add(Integer.MIN_VALUE); starts.add(Integer.MAX_VALUE);
        ends.add(Integer.MIN_VALUE);   ends.add(Integer.MAX_VALUE);
    }

    // 返回 starts 中第一个 >= val 的下标
    private int bisectLeft(int val) {
        int lo = 0, hi = starts.size();
        while (lo < hi) {
            int m = (lo + hi) >>> 1;
            if (starts.get(m) < val) lo = m + 1; else hi = m;
        }
        return lo;
    }

    public void addNum(int val) {
        if (used.contains(val)) return;
        used.add(val);
        int i = bisectLeft(val) - 1;
        if (ends.get(i) + 1 == val && val + 1 == starts.get(i + 1)) {
            // val 填补两个区间之间的间隙，合并
            starts.remove(i + 1);
            ends.remove(i);
        } else if (ends.get(i) + 1 == val) {
            ends.set(i, ends.get(i) + 1);     // 紧邻当前区间结束点
        } else if (starts.get(i + 1) == val + 1) {
            starts.set(i + 1, starts.get(i + 1) - 1); // 紧邻下一个区间起始点
        } else if (val > ends.get(i)) {
            // 独立新区间，插入到 i+1
            starts.add(i + 1, val);
            ends.add(i + 1, val);
        }
    }

    public List<List<Integer>> getIntervals() {
        List<List<Integer>> res = new ArrayList<>();
        for (int i = 1; i + 1 < starts.size(); i++) // 去掉首尾哨兵
            res.add(Arrays.asList(starts.get(i), ends.get(i)));
        return res;
    }
}
