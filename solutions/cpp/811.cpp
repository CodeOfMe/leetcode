// 811. Subdomain Visit Count
#include "common.h"

class Solution {
public:
    // 统计每个域名及其所有父域的访问量，返回 "count domain" 字符串数组。
    vector<string> subdomainVisits(vector<string>& cpdomains) {
        unordered_map<string, long long> counter;
        for (string& cpdomain : cpdomains) {
            // 把空格换成点再按点切分，第一段是访问量，其余是各段域名
            string s = cpdomain;
            size_t sp = s.find(' ');
            long long count = atoll(s.substr(0, sp).c_str());
            vector<string> domains;
            string rest = s.substr(sp + 1);
            size_t pos = 0;
            while ((pos = rest.find('.')) != string::npos) {
                domains.push_back(rest.substr(0, pos));
                rest.erase(0, pos + 1);
            }
            domains.push_back(rest);
            // 从第 i 段拼到末尾，作为一个域名累加
            for (int i = 0; i < (int)domains.size(); i++) {
                string key;
                for (int j = i; j < (int)domains.size(); j++) {
                    if (j > i) key += ".";
                    key += domains[j];
                }
                counter[key] += count;
            }
        }
        vector<string> res;
        for (auto& [k, v] : counter) {
            res.push_back(to_string(v) + " " + k);
        }
        return res;
    }
};
