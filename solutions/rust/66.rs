// 66. Plus One
impl Solution {
    pub fn plus_one(mut digits: Vec<i32>) -> Vec<i32> {
        // 从末位加 1，逐位进位；若仍进位在头部补 1
        let mut carry = 1;
        let mut i = digits.len();
        while i > 0 && carry > 0 {
            i -= 1;
            let sum = digits[i] + carry;
            digits[i] = sum % 10;
            carry = sum / 10;
        }
        if carry > 0 {
            digits.insert(0, 1);
        }
        digits
    }
}
