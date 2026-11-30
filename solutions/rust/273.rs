// 273. Integer to English Words
impl Solution {
    // 初始化小于20、十位数和千位数的单词列表
    fn less_than20() -> &'static [&'static str] {
        &["", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
          "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen",
          "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"]
    }
    fn tens() -> &'static [&'static str] {
        &["", "Ten", "Twenty", "Thirty", "Forty", "Fifty", "Sixty",
          "Seventy", "Eighty", "Ninety"]
    }
    fn thousands() -> &'static [&'static str] {
        &["", "Thousand", "Million", "Billion"]
    }

    // helper: 把 [0,999] 转成英文并带尾随空格
    fn helper(num: i32) -> String {
        if num == 0 {
            return String::new();
        } else if num < 20 {
            return format!("{} ", Self::less_than20()[num as usize]);
        } else if num < 100 {
            return format!("{} ", Self::tens()[num as usize / 10]) + &Self::helper(num % 10);
        }
        format!("{} Hundred ", Self::less_than20()[num as usize / 100]) + &Self::helper(num % 100)
    }

    pub fn number_to_words(num: i32) -> String {
        // 如果输入数字为0，直接返回"Zero"
        if num == 0 {
            return "Zero".to_string();
        }

        let mut num = num;
        let mut res = String::new();
        // 遍历千位数数组，处理当前部分并加到结果字符串前部
        for i in 0..Self::thousands().len() {
            if num % 1000 != 0 {
                let mut part = Self::helper(num % 1000);
                part.push_str(Self::thousands()[i]);
                part.push(' ');
                part.push_str(&res);
                res = part;
            }
            num /= 1000;
        }
        // strip 前后空白
        res.trim().to_string()
    }
}
