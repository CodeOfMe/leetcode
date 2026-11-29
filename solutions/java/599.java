// 599. Minimum Index Sum of Two Lists
import java.util.*;

class Solution {
    public String[] findRestaurant(String[] list1, String[] list2) {
        // 建立 list2 索引
        Map<String, Integer> idx2 = new HashMap<>();
        for (int j = 0; j < list2.length; j++) idx2.put(list2[j], j);

        // 存储公共餐厅及其索引和
        Map<String, Integer> dic = new HashMap<>();
        for (int i = 0; i < list1.length; i++) {
            if (idx2.containsKey(list1[i])) {
                dic.put(list1[i], i + idx2.get(list1[i]));
            }
        }

        // 找到最小索引和
        int minIndexSum = Integer.MAX_VALUE;
        for (int v : dic.values()) minIndexSum = Math.min(minIndexSum, v);

        List<String> res = new ArrayList<>();
        for (Map.Entry<String, Integer> e : dic.entrySet()) {
            if (e.getValue() == minIndexSum) res.add(e.getKey());
        }
        return res.toArray(new String[0]);
    }
}
