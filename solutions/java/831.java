// 831. Masking Personal Information
import java.util.*;
class Solution {
    public String maskPII(String S) {
        // 邮箱：含 '@'
        if (S.contains("@")) {
            String s = S.toLowerCase();
            int at = s.indexOf('@');
            String name = s.substring(0, at);
            return name.charAt(0) + "*****" + name.charAt(name.length() - 1) + "@" + s.substring(at + 1);
        }
        // 电话：仅提取数字
        StringBuilder digits = new StringBuilder();
        for (char c : S.toCharArray()) if (Character.isDigit(c)) digits.append(c);
        int dn = digits.length();
        String last4 = digits.substring(dn - 4);
        if (dn > 10) return "+" + "*".repeat(dn - 10) + "-***-***-" + last4;
        return "***-***-" + last4;
    }
}
