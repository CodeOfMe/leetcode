// 1233. Remove Sub-Folders from the Filesystem
#include "common.h"

class Solution {
public:
    vector<string> removeSubfolders(vector<string>& folder) {
        // 使用集合存储所有文件夹，以提高查找效率
        unordered_set<string> st(folder.begin(), folder.end());

        // 遍历每个文件夹，检查其某个父路径是否也在集合中
        for (auto& f : folder) {
            bool removed = false;
            for (int i = 0; i < (int)f.size(); i++) {
                if (f[i] != '/') continue;
                if (i == 0) continue;             // 空前缀跳过；整体 p != f 由边界自然排除
                if (st.count(f.substr(0, i))) { removed = true; break; }
            }
            if (removed) st.erase(f);             // st.discard(f)
        }

        // 返回最终的不包含子文件夹的文件夹列表
        return vector<string>(st.begin(), st.end());
    }
};
