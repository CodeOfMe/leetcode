// 690. Employee Importance
#include "common.h"
class Employee {
public:
    int id;
    int importance;
    vector<int> subordinates;
};

class Solution {
public:
    unordered_map<int, Employee*> dic;
    int val;

    // 递归累加当前员工及其下属的重要性
    void dfs(int id) {
        val += dic[id]->importance;
        for (int sub : dic[id]->subordinates) dfs(sub);
    }

    int getImportance(vector<Employee*> employees, int id) {
        for (Employee* e : employees) dic[e->id] = e;
        val = 0;
        dfs(id);
        return val;
    }
};
