// 1125. The Smallest Sufficient Team
import java.util.*;
class Solution {
    public List<Integer> smallestSufficientTeam(String[] req_skills, List<List<String>> people) {
        int n = req_skills.length, m = people.size();
        Map<String, Integer> key = new HashMap<>(); // 技能 -> 索引
        for (int i = 0; i < n; i++) key.put(req_skills[i], i);
        Map<Integer, List<Integer>> dp = new HashMap<>(); // 技能集 -> 人员集合
        dp.put(0, new ArrayList<>());
        for (int i = 0; i < m; i++) {
            int his = 0; // 当前人的技能状态
            for (String skill : people.get(i))
                if (key.containsKey(skill)) his |= 1 << key.get(skill);
            // 快照当前 dp 的键，避免边遍历边修改
            List<Integer> cur = new ArrayList<>(dp.keySet());
            for (int skillSet : cur) {
                List<Integer> need = dp.get(skillSet);
                int withHim = skillSet | his;
                if (withHim == skillSet) continue;
                List<Integer> old = dp.get(withHim);
                if (old == null || old.size() > need.size() + 1) {
                    List<Integer> v = new ArrayList<>(need);
                    v.add(i);
                    dp.put(withHim, v);
                }
            }
        }
        return dp.get((1 << n) - 1);
    }
}
