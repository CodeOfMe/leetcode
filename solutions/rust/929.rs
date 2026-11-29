// 929. Unique Email Addresses
use std::collections::HashSet;

impl Solution {
    // 计算去重后的有效唯一邮箱数量
    pub fn num_unique_emails(emails: Vec<String>) -> i32 {
        let mut rec: HashSet<String> = HashSet::new();
        for email in emails {
            let mut parts = email.split('@');
            let local = parts.next().unwrap();
            let domain = parts.next().unwrap();
            // 移除 '+' 及之后内容，并去掉 '.'
            let local = local.split('+').next().unwrap();
            let local: String = local.chars().filter(|&c| c != '.').collect();
            rec.insert(format!("{}@{}", local, domain));
        }
        rec.len() as i32
    }
}
