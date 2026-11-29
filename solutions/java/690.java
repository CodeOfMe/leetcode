// 690. Employee Importance
import java.util.*;

class Employee {
    public int id;
    public int importance;
    public List<Integer> subordinates;
}

class Solution {
    Map<Integer, Employee> dic;
    int val;

    // 递归累加当前员工及其下属的重要性
    void dfs(int id) {
        val += dic.get(id).importance;
        for (int sub : dic.get(id).subordinates) dfs(sub);
    }

    public int getImportance(List<Employee> employees, int id) {
        dic = new HashMap<>();
        for (Employee e : employees) dic.put(e.id, e);
        val = 0;
        dfs(id);
        return val;
    }
}
