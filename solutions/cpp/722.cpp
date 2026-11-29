// 722. Remove Comments
#include "common.h"
class Solution {
public:
    vector<string> removeComments(vector<string>& source) {
        vector<string> res;
        bool block = false, cont = false;
        int blockStart = -1;
        string cache;
        for (const string& line : source) {  // 遍历每一行代码
            if (!cont) cache = "";  // 当前行不在块注释中则重新初始化缓存
            for (int i = 0; i < (int)line.size(); i++) {  // 遍历当前行每个字符
                char c = line[i];
                if (!block) cache += c;  // 不在块注释中，把字符加入缓存

                string tail = cache.size() >= 2 ? cache.substr(cache.size() - 2) : cache;
                if (tail == "//") {  // 缓存末尾是单行注释
                    cache = cache.substr(0, cache.size() - 2);
                    break;
                } else if (tail == "/*") {  // 找到块注释开始
                    blockStart = i;
                    cache = cache.substr(0, cache.size() - 2);
                    block = true;
                } else {
                    // line[i-1:i+1] == "*/" and blockStart < i - 1
                    string seg = (i >= 1) ? line.substr(i - 1, 2) : string();
                    if (seg == "*/" && blockStart < i - 1) {
                        block = false;  // 结束块注释
                    }
                }
            }
            if (!block) {
                if (!cache.empty()) res.push_back(cache);
            } else {
                cont = true;
                blockStart = -1;
            }
        }
        return res;
    }
};
