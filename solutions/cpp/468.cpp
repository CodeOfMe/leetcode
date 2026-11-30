// 468. Validate IP Address
#include "common.h"

class Solution {
    // 按分隔符切分，保留空片段（与 Python split 行为一致）
    vector<string> split(const string& s, char delim) {
        vector<string> parts;
        string cur;
        for (char c : s) {
            if (c == delim) { parts.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        parts.push_back(cur);
        return parts;
    }

    static bool isDigit(char c) { return c >= '0' && c <= '9'; }
    static bool isHex(char c) {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
    }

    // IPv4 片段：首字符为数字，整体可解析为 <256 的整数，且无前导零（除非就是 "0"）
    bool validV4(const string& num) {
        if (num.empty()) return false;
        if (!isDigit(num[0])) return false;
        long val = 0;
        for (char c : num) {
            if (!isDigit(c)) return false;
            val = val * 10 + (c - '0');
            if (val >= 256) return false;
        }
        // 以 '0' 开头但不等于 "0" 视为无效
        if (!(num[0] != '0' || num == "0")) return false;
        return true;
    }

    // IPv6 片段：首字符为十六进制，整体可解析为 [0,65536) 的十六进制整数，长度 <= 4
    bool validV6(const string& num) {
        if (num.empty()) return false;
        if (!isHex(num[0])) return false;
        if ((int)num.size() > 4) return false;
        long val = 0;
        for (char c : num) {
            int d;
            if (c >= '0' && c <= '9') d = c - '0';
            else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
            else return false;
            val = val * 16 + d;
        }
        return val >= 0 && val < 65536;
    }

public:
    string validIPAddress(string IP) {
        vector<string> ip4 = split(IP, '.');
        if (ip4.size() == 4) {
            for (const string& num : ip4) if (!validV4(num)) return "Neither";
            return "IPv4";
        }
        vector<string> ip6 = split(IP, ':');
        if (ip6.size() == 8) {
            for (const string& num : ip6) if (!validV6(num)) return "Neither";
            return "IPv6";
        }
        return "Neither";
    }
};
