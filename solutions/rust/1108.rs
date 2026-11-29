// 1108. Defanging an IP Address
impl Solution {
    pub fn defang_ip_addr(address: String) -> String {
        // 把每个 "." 替换成 "[.]"
        address.replace(".", "[.]")
    }
}
