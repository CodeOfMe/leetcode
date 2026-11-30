// 273. Integer to English Words
#include "common.h"
class Solution {
    vector<string> lessThan20 = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
        "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
        "Seventeen", "Eighteen", "Nineteen"};
    vector<string> tens = {"", "Ten", "Twenty", "Thirty", "Forty", "Fifty", "Sixty",
        "Seventy", "Eighty", "Ninety"};
    vector<string> thousands = {"", "Thousand", "Million", "Billion"};

    // helper: 把 [0,999] 转成英文并带尾随空格
    string helper(int num) {
        if (num == 0) return "";
        if (num < 20) return lessThan20[num] + " ";
        if (num < 100) return tens[num / 10] + " " + helper(num % 10);
        return lessThan20[num / 100] + " Hundred " + helper(num % 100);
    }

public:
    string numberToWords(int num) {
        if (num == 0) return "Zero";
        string res = "";
        for (int i = 0; i < (int)thousands.size(); i++) {
            if (num % 1000) {
                res = helper(num % 1000) + thousands[i] + " " + res;
            }
            num /= 1000;
        }
        // strip 前后空白
        size_t b = res.find_first_not_of(' ');
        size_t e = res.find_last_not_of(' ');
        return res.substr(b, e - b + 1);
    }
};
