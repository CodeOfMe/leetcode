// 468. Validate IP Address
import java.util.*;

class Solution {
    // 按分隔符切分，保留空片段（与 Python split 行为一致）
    private String[] split(String s, char delim) {
        List<String> parts = new ArrayList<>();
        StringBuilder cur = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == delim) { parts.add(cur.toString()); cur.setLength(0); }
            else cur.append(c);
        }
        parts.add(cur.toString());
        return parts.toArray(new String[0]);
    }

    private static boolean isDigit(char c) { return c >= '0' && c <= '9'; }
    private static boolean isHex(char c) {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
    }

    // IPv4 片段：首字符为数字，整体可解析为 <256 的整数，且无前导零（除非就是 "0"）
    private boolean validV4(String num) {
        if (num.isEmpty()) return false;
        if (!isDigit(num.charAt(0))) return false;
        long val = 0;
        for (int i = 0; i < num.length(); i++) {
            char c = num.charAt(i);
            if (!isDigit(c)) return false;
            val = val * 10 + (c - '0');
            if (val >= 256) return false;
        }
        // 以 '0' 开头但不等于 "0" 视为无效
        if (!(num.charAt(0) != '0' || num.equals("0"))) return false;
        return true;
    }

    // IPv6 片段：首字符为十六进制，整体可解析为 [0,65536) 的十六进制整数，长度 <= 4
    private boolean validV6(String num) {
        if (num.isEmpty()) return false;
        if (!isHex(num.charAt(0))) return false;
        if (num.length() > 4) return false;
        long val = 0;
        for (int i = 0; i < num.length(); i++) {
            char c = num.charAt(i);
            int d;
            if (c >= '0' && c <= '9') d = c - '0';
            else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
            else return false;
            val = val * 16 + d;
        }
        return val >= 0 && val < 65536;
    }

    public String validIPAddress(String IP) {
        String[] ip4 = split(IP, '.');
        if (ip4.length == 4) {
            for (String num : ip4) if (!validV4(num)) return "Neither";
            return "IPv4";
        }
        String[] ip6 = split(IP, ':');
        if (ip6.length == 8) {
            for (String num : ip6) if (!validV6(num)) return "Neither";
            return "IPv6";
        }
        return "Neither";
    }
}
