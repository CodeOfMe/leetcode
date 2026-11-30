// 677. Map Sum Pairs
import java.util.*;

// 用一个哈希表保存 key->val；sum 时遍历所有 key 比较前缀。
class MapSum {
    Map<String, Integer> dic;

    public MapSum() {
        dic = new HashMap<>();
    }

    public void insert(String key, int val) {
        dic.put(key, val);
    }

    public int sum(String prefix) {
        int sm = 0;
        for (Map.Entry<String, Integer> e : dic.entrySet()) {
            if (e.getKey().startsWith(prefix)) sm += e.getValue();
        }
        return sm;
    }
}
