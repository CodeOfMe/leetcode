// 929. Unique Email Addresses
#include "common.h"
class Solution {
public:
    // 用集合存去重后的有效邮箱数量
    int numUniqueEmails(vector<string>& emails) {
        unordered_set<string> rec;
        for (string& email : emails) {
            size_t at = email.find('@');
            string local = email.substr(0, at);
            string domain = email.substr(at);   // 含 '@'
            // 移除 '+' 及之后内容，并去掉 '.'
            size_t plus = local.find('+');
            if (plus != string::npos) local = local.substr(0, plus);
            string nl;
            for (char c : local) if (c != '.') nl.push_back(c);
            rec.insert(nl + domain);
        }
        return (int)rec.size();
    }
};
