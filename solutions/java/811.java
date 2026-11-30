// 811. Subdomain Visit Count
import java.util.*;
class Solution {
    // 统计每个域名及其所有父域的访问量，返回 "count domain" 字符串列表。
    public List<String> subdomainVisits(String[] cpdomains) {
        Map<String, Long> counter = new HashMap<>();
        for (String cpdomain : cpdomains) {
            // 空格分隔访问量与域名
            int sp = cpdomain.indexOf(' ');
            long count = Long.parseLong(cpdomain.substring(0, sp));
            // 域名按点切分成各段
            String[] domains = cpdomain.substring(sp + 1).split("\\.");
            // 从第 i 段拼到末尾，作为一个域名累加
            for (int i = 0; i < domains.length; i++) {
                StringBuilder sb = new StringBuilder();
                for (int j = i; j < domains.length; j++) {
                    if (j > i) sb.append('.');
                    sb.append(domains[j]);
                }
                String key = sb.toString();
                counter.put(key, counter.getOrDefault(key, 0L) + count);
            }
        }
        List<String> res = new ArrayList<>();
        for (Map.Entry<String, Long> e : counter.entrySet()) {
            res.add(e.getValue() + " " + e.getKey());
        }
        return res;
    }
}
