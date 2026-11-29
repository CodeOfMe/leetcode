// 621. Task Scheduler
import java.util.*;
class Solution {
    public int leastInterval(char[] tasks, int n) {
        // 统计每个任务出现的次数并排序
        Map<Character, Integer> c = new HashMap<>();
        for (char t : tasks) c.merge(t, 1, Integer::sum);
        List<Integer> cnt = new ArrayList<>(c.values());
        Collections.sort(cnt);

        // 计算最大频率的任务的数量，并计算初始空闲槽数
        int maxFreq = cnt.get(cnt.size() - 1);
        int idles = (maxFreq - 1) * n;

        // 减去最小间隔中可以利用的最大空闲时间
        for (int i = 0; i < cnt.size() - 1; i++)
            idles -= Math.min(cnt.get(i), maxFreq - 1);

        // 返回需要的空闲时间单位数量，考虑边界情况
        return (idles > 0) ? (idles + tasks.length) : tasks.length;
    }
}
