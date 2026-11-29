// 1169. Invalid Transactions
import java.util.*;
class Solution {
    // 非法：金额 > 1000，或与同名其它交易时间差 <=60 且城市不同。
    // 仿 Python：按时间排序处理，维护每个 name 的历史索引列表，倒序回看近 60 分钟。
    public List<String> invalidTransactions(String[] transactions) {
        int n = transactions.length;
        String[] name = new String[n], time = new String[n], amount = new String[n], city = new String[n];
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            String[] p = transactions[i].split(",");
            name[i] = p[0]; time[i] = p[1]; amount[i] = p[2]; city[i] = p[3];
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> Integer.parseInt(time[a]) - Integer.parseInt(time[b]));
        Set<String> ret = new HashSet<>();
        Map<String, List<Integer>> last = new HashMap<>();
        for (int idx : order) {
            int tm = Integer.parseInt(time[idx]);
            if (Integer.parseInt(amount[idx]) > 1000)
                ret.add(name[idx] + "," + time[idx] + "," + amount[idx] + "," + city[idx]);
            List<Integer> v = last.get(name[idx]);
            if (v != null) {
                for (int t = v.size() - 1; t >= 0; t--) {
                    int j = v.get(t);
                    if (tm - Integer.parseInt(time[j]) > 60) break;
                    if (!city[idx].equals(city[j])) {
                        ret.add(name[idx] + "," + time[j] + "," + amount[j] + "," + city[j]);
                        ret.add(name[idx] + "," + time[idx] + "," + amount[idx] + "," + city[idx]);
                    }
                }
                v.add(idx);
            } else {
                List<Integer> nv = new ArrayList<>();
                nv.add(idx);
                last.put(name[idx], nv);
            }
        }
        return new ArrayList<>(ret);
    }
}
