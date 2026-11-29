// 68. Text Justification
#include "common.h"
class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        // 贪心凑行；非末行两端对齐，末行左对齐
        vector<string> res;
        int used = 0;
        vector<string> line;
        for (int idx = 0; idx < (int)words.size(); idx++) {
            string& w = words[idx];
            if (line.empty() || (int)w.size() + used + (int)line.size() <= maxWidth) {
                used += w.size();
                line.push_back(w);
            } else {
                string buf;
                if (line.size() == 1) {
                    buf = line[0];
                    buf.append(maxWidth - used, ' ');
                } else {
                    int br = (maxWidth - used) / ((int)line.size() - 1);
                    int extra = (maxWidth - used) % ((int)line.size() - 1);
                    buf = line[0];
                    for (int k = 1; k < (int)line.size(); k++) {
                        buf.append(br + (k - 1 < extra ? 1 : 0), ' ');
                        buf += line[k];
                    }
                }
                res.push_back(buf);
                used = w.size();
                line.clear();
                line.push_back(w);
            }
        }
        // 最后一行左对齐
        string buf;
        for (int k = 0; k < (int)line.size(); k++) {
            if (k) buf += ' ';
            buf += line[k];
        }
        buf.append(maxWidth - (int)buf.size(), ' ');
        res.push_back(buf);
        return res;
    }
};
