// 273. Integer to English Words
import java.util.*;
class Solution {
    // 初始化小于20、十位数和千位数的单词列表
    String[] lessThan20 = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
        "Seventeen", "Eighteen", "Nineteen"};
    String[] tens = {"", "Ten", "Twenty", "Thirty", "Forty", "Fifty", "Sixty",
        "Seventy", "Eighty", "Ninety"};
    String[] thousands = {"", "Thousand", "Million", "Billion"};

    // helper: 把 [0,999] 转成英文并带尾随空格
    String helper(int num) {
        if (num == 0) return "";
        if (num < 20) return lessThan20[num] + " ";
        if (num < 100) return tens[num / 10] + " " + helper(num % 10);
        return lessThan20[num / 100] + " Hundred " + helper(num % 100);
    }

    public String numberToWords(int num) {
        // 如果输入数字为0，直接返回"Zero"
        if (num == 0) return "Zero";

        String res = "";
        // 遍历千位数数组，处理当前部分并加到结果字符串前部
        for (int i = 0; i < thousands.length; i++) {
            if (num % 1000 != 0) {
                res = helper(num % 1000) + thousands[i] + " " + res;
            }
            num /= 1000;
        }
        // 去掉前后空白
        return res.trim();
    }
}
