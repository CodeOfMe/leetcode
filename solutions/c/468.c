// 468. Validate IP Address
#include "common.h"

// 按分隔符切分字符串，保留空片段（与 Python split 行为一致）
static int split(const char* s, char delim, char*** out) {
    int parts = 1;
    for (const char* p = s; *p; p++) if (*p == delim) parts++;
    char** arr = (char**)malloc(sizeof(char*) * parts);
    int idx = 0;
    const char* start = s;
    for (const char* p = s; ; p++) {
        if (*p == delim || *p == '\0') {
            int len = (int)(p - start);
            arr[idx] = (char*)malloc(len + 1);
            memcpy(arr[idx], start, len);
            arr[idx][len] = '\0';
            idx++;
            start = p + 1;
            if (*p == '\0') break;
        }
    }
    *out = arr;
    return parts;
}

static bool is_digit(char c) { return c >= '0' && c <= '9'; }
static bool is_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

// IPv4 片段：首字符为数字，整体可解析为 <256 的整数，且无前导零（除非就是 "0"）
static bool valid_v4_part(const char* num) {
    int len = (int)strlen(num);
    if (len == 0) return false;          // 空片段：Python 里 num[0] 触发异常 -> Neither
    if (!is_digit(num[0])) return false;
    long val = 0;
    for (int i = 0; i < len; i++) {
        if (!is_digit(num[i])) return false; // 非数字：int() 抛异常 -> Neither
        val = val * 10 + (num[i] - '0');
        if (val >= 256) return false;
    }
    if (val >= 256) return false;
    // 以 '0' 开头但不等于 "0" 视为无效
    if (!(num[0] != '0' || strcmp(num, "0") == 0)) return false;
    return true;
}

// IPv6 片段：首字符为十六进制，整体可解析为 [0,65536) 的十六进制整数，长度 <= 4
static bool valid_v6_part(const char* num) {
    int len = (int)strlen(num);
    if (len == 0) return false;
    if (!is_hex(num[0])) return false;
    if (len > 4) return false;
    long val = 0;
    for (int i = 0; i < len; i++) {
        int d;
        if (num[i] >= '0' && num[i] <= '9') d = num[i] - '0';
        else if (num[i] >= 'a' && num[i] <= 'f') d = num[i] - 'a' + 10;
        else if (num[i] >= 'A' && num[i] <= 'F') d = num[i] - 'A' + 10;
        else return false; // 非法字符：int(num,16) 抛异常 -> Neither
        val = val * 16 + d;
    }
    if (!(val >= 0 && val < 65536)) return false;
    return true;
}

static char* dupstr(const char* s) {
    char* r = (char*)malloc(strlen(s) + 1);
    strcpy(r, s);
    return r;
}

char* validIPAddress(char* IP) {
    char** ip4 = NULL;
    int n4 = split(IP, '.', &ip4);
    if (n4 == 4) {
        bool ok = true;
        for (int i = 0; i < 4; i++) if (!valid_v4_part(ip4[i])) { ok = false; break; }
        for (int i = 0; i < n4; i++) free(ip4[i]);
        free(ip4);
        return dupstr(ok ? "IPv4" : "Neither");
    }
    for (int i = 0; i < n4; i++) free(ip4[i]);
    free(ip4);

    char** ip6 = NULL;
    int n6 = split(IP, ':', &ip6);
    if (n6 == 8) {
        bool ok = true;
        for (int i = 0; i < 8; i++) if (!valid_v6_part(ip6[i])) { ok = false; break; }
        for (int i = 0; i < n6; i++) free(ip6[i]);
        free(ip6);
        return dupstr(ok ? "IPv6" : "Neither");
    }
    for (int i = 0; i < n6; i++) free(ip6[i]);
    free(ip6);

    return dupstr("Neither");
}
