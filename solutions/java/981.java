// 981. Time Based Key-Value Store
import java.util.*;

// 每个 key 对应两个平行列表：times 存递增时间戳，values 存对应值。
// get 用二分（binarySearch）定位最后一个 <= timestamp 的值。
class TimeMap {
    Map<String, List<Integer>> times;
    Map<String, List<String>> values;

    public TimeMap() {
        times = new HashMap<>();
        values = new HashMap<>();
    }

    public void set(String key, String value, int timestamp) {
        times.computeIfAbsent(key, k -> new ArrayList<>()).add(timestamp);
        values.computeIfAbsent(key, k -> new ArrayList<>()).add(value);
    }

    public String get(String key, int timestamp) {
        List<Integer> ts = times.get(key);
        if (ts == null) return "";
        // 找第一个 > timestamp 的下标，前一个即 <= timestamp
        int lo = 0, hi = ts.size();
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (ts.get(mid) <= timestamp) lo = mid + 1;
            else hi = mid;
        }
        return lo > 0 ? values.get(key).get(lo - 1) : "";
    }
}
