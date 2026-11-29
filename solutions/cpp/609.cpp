// 609. Duplicate File in System
#include "common.h"
#include <sstream>
class Solution {
public:
    // 查找重复文件：用哈希表把相同内容的文件路径归到一起，返回长度>1的组。
    vector<vector<string>> findDuplicate(vector<string>& paths) {
        unordered_map<string, vector<string>> dic;   // content -> 完整路径列表
        for (string& path : paths) {
            // 分割路径字符串：root 是根目录，其余是文件名(内容)
            istringstream ss(path);
            string root, file;
            ss >> root;
            while (ss >> file) {
                // 拆分文件名和内容： name(content)
                size_t paren = file.find('(');
                string name = file.substr(0, paren);
                string content = file.substr(paren + 1);
                if (!content.empty() && content.back() == ')') content.pop_back();  // 去除尾部 ')'
                dic[content].push_back(root + "/" + name);
            }
        }
        vector<vector<string>> res;
        for (auto& kv : dic)
            if (kv.second.size() > 1) res.push_back(kv.second);   // 返回所有重复文件列表
        return res;
    }
};
