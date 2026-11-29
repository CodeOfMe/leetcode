// 690. Employee Importance
#include "common.h"

// 题面私有类型，按 LeetCode C 模板在文件内定义最小结构体
struct Employee {
    int id;
    int importance;
    int* subordinates;
    int subordinatesSize;
};

// 递归累加当前员工及其所有下属的重要性
static int dfs(struct Employee** employees, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (employees[i]->id == id) {
            int total = employees[i]->importance;
            for (int s = 0; s < employees[i]->subordinatesSize; s++)
                total += dfs(employees, n, employees[i]->subordinates[s]);
            return total;
        }
    }
    return 0;
}

int getImportance(struct Employee** employees, int employeesSize, int id) {
    return dfs(employees, employeesSize, id);
}
