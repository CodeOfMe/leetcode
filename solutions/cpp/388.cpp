// 388. Longest Absolute File Path
#include "common.h"
#include <sstream>
class Solution {
public:
    // 按行处理，depth 为前导制表符数，pathlen[d] 记录深度 d 的路径长度
    int lengthLongestPath(string input) {
        int maxlen = 0;
        unordered_map<int, int> pathlen{{0, 0}};  // key 深度 -> 路径长度
        string line;
        stringstream ss(input);
        while (getline(ss, line)) {
            int depth = 0;
            while (depth < (int)line.size() && line[depth] == '\t') depth++;
            string name = line.substr(depth);  // 去掉前导制表符
            if (name.find('.') != string::npos)  // 文件
                maxlen = max(maxlen, pathlen[depth] + (int)name.size());
            else  // 目录，+1 为斜杠
                pathlen[depth + 1] = pathlen[depth] + (int)name.size() + 1;
        }
        return maxlen;
    }
};
