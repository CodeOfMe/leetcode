// 929. Unique Email Addresses
import java.util.*;
class Solution {
    // 计算去重后的唯一有效邮箱数量
    public int numUniqueEmails(String[] emails) {
        Set<String> rec = new HashSet<>();
        for (String email : emails) {
            String[] parts = email.split("@");
            String local = parts[0], domain = parts[1];
            // 移除 '+' 及之后内容，并去掉 '.'
            local = local.split("\\+")[0].replace(".", "");
            rec.add(local + "@" + domain);
        }
        return rec.size();
    }
}
