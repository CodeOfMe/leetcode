// 726. Number of Atoms
use std::collections::{BTreeMap, HashMap};

impl Solution {
    pub fn count_of_atoms(formula: String) -> String {
        // 从右向左扫描：coeff 为当前括号层级的倍数，stack 保存各层括号内的计数
        let mut dic: HashMap<String, i32> = HashMap::new();
        let mut coeff: i32 = 1;
        let mut stack: Vec<i32> = Vec::new();
        let mut elem: String = String::new();
        let mut cnt: i32 = 0;
        let mut i: u32 = 0;

        for c in formula.chars().rev() {
            if c.is_ascii_digit() {
                // 累加当前数字（反序，所以按 10^i 加权）
                cnt += (c as i32 - '0' as i32) * 10i32.pow(i);
                i += 1;
            } else if c == ')' {
                // 右括号：把括号内的个数压栈，并放大系数
                stack.push(cnt);
                coeff *= cnt;
                i = 0;
                cnt = 0;
            } else if c == '(' {
                // 左括号：弹出栈顶作为除数，缩小系数
                coeff /= stack.pop().unwrap();
                i = 0;
                cnt = 0;
            } else if c.is_uppercase() {
                // 元素名首字母（大写），保存上一个已累积的元素个数
                elem.push(c);
                let name: String = elem.chars().rev().collect();
                let add = if cnt == 0 { 1 } else { cnt } * coeff;
                *dic.entry(name).or_insert(0) += add;
                elem.clear();
                i = 0;
                cnt = 0;
            } else {
                // 小写字母：继续构建元素名
                elem.push(c);
            }
        }

        // 按字母顺序输出，个数大于 1 才显示
        let mut out = String::new();
        let mut ordered: BTreeMap<&String, &i32> = BTreeMap::new();
        for (k, v) in &dic {
            ordered.insert(k, v);
        }
        for (k, v) in ordered {
            out.push_str(k);
            if *v > 1 {
                out.push_str(&v.to_string());
            }
        }
        out
    }
}
