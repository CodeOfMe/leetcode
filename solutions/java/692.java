// 692. Top K Frequent Words
import java.util.*;
class Solution {
    // 统计词频后按 (-频率, 字典序) 排序，取前 k 个
    public List<String> topKFrequent(String[] words, int k) {
        Map<String, Integer> cnt = new HashMap<>();
        for (String w : words) cnt.merge(w, 1, Integer::sum);
        PriorityQueue<Map.Entry<String, Integer>> pq = new PriorityQueue<>(
            (a, b) -> a.getValue().equals(b.getValue())
                ? a.getKey().compareTo(b.getKey())
                : b.getValue() - a.getValue());
        pq.addAll(cnt.entrySet());
        List<String> res = new ArrayList<>();
        for (int i = 0; i < k; i++) res.add(pq.poll().getKey());
        return res;
    }
}
