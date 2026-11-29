// 690. Employee Importance
use std::collections::HashMap;

#[derive(Debug, Clone)]
pub struct Employee {
    pub id: i32,
    pub importance: i32,
    pub subordinates: Vec<i32>,
}

impl Solution {
    // 递归累加当前员工及其下属的重要性
    pub fn get_importance(employees: Vec<Employee>, id: i32) -> i32 {
        let dic: HashMap<i32, &Employee> = employees.iter().map(|e| (e.id, e)).collect();
        let mut val = 0;
        let mut st = vec![id];
        while let Some(cur) = st.pop() {
            if let Some(e) = dic.get(&cur) {
                val += e.importance;
                for &sub in &e.subordinates {
                    st.push(sub);
                }
            }
        }
        val
    }
}
