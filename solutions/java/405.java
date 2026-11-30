// 405. Convert a Number to Hexadecimal
class Solution {
    // 将给定的整数转换为16进制字符串
    public String toHex(int num) {
        if (num == 0) return "0";
        // 用于映射16进制字符
        String mp = "0123456789abcdef";
        StringBuilder sb = new StringBuilder();
        // 用逻辑右移处理负数的补码
        int n = num;
        // 处理8次循环，int 型整数最多用8个16进制位表示
        for (int i = 0; i < 8; i++) {
            int x = n & 15;        // 取最低四位进行转换
            sb.append(mp.charAt(x)); // 获取对应的十六进制字符
            n >>>= 4;               // 逻辑右移4位，处理下一位
        }
        // 移除前导零，结果逆序输出
        String ans = sb.reverse().toString();
        int p = 0;
        while (p < ans.length() && ans.charAt(p) == '0') p++;
        return ans.substring(p);
    }
}
