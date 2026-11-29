// 591. Tag Value Validator
#include <string>
#include <vector>
using namespace std;

class Solution {
    static const string CDATA_BEGIN;
    static const string CDATA_END;

    // 收集从索引 i 开始的标签内容；遇到 '>' 结束，否则返回空串标记
    bool collectTag(const string& S, int i, string& out) {
        int j = i;
        for (; j < (int)S.size(); j++) {
            if (S[j] == '>') break;
        }
        if (j == (int)S.size()) return false;  // 未遇到 '>'
        out = S.substr(i + 1, j - (i + 1));
        return true;
    }

    // 判断 tag 是否有效：长度 1..9 且仅含大写字母
    bool validTag(const string& tag) {
        if (tag.size() < 1 || tag.size() > 9) return false;
        for (char c : tag) {
            if (!(c >= 'A' && c <= 'Z')) return false;
        }
        return true;
    }

public:
    bool isValid(string S) {
        // 检查输入格式
        if (S.empty() || S[0] != '<') return false;

        string tag;
        if (!collectTag(S, 0, tag)) return false;
        string open = "<" + tag + ">";
        string close = "</" + tag + ">";
        // 必须以 <tag> 开头、</tag> 结尾，且外层标签合法
        if (S.compare(0, open.size(), open) != 0) return false;
        if (S.size() < close.size() || S.compare(S.size() - close.size(), close.size(), close) != 0) return false;
        if (!validTag(tag)) return false;

        // 去除已验证的起始和结束标签（对齐 Python 的宽松切片：越界则为空串）
        int start = (int)tag.size() + 2;
        int stop = (int)S.size() - ((int)tag.size() + 3);
        if (start < 0) start = 0;
        if (stop < 0) stop = 0;
        S = (start < stop) ? S.substr(start, stop - start) : string();

        int i = 0;
        vector<string> stack;
        while (i < (int)S.size()) {
            if (S[i] == '<') {
                if (!collectTag(S, i, tag)) return false;
                if (tag.compare(0, CDATA_BEGIN.size(), CDATA_BEGIN) == 0) {
                    // 检查 CDATA 区段
                    while (i < (int)S.size() && S.compare(i, 3, CDATA_END) != 0) i++;
                    if (S.compare(i, 3, CDATA_END) != 0) return false;
                    i += 2;
                } else if (!tag.empty() && tag[0] == '/') {
                    // 检查结束标签
                    tag = tag.substr(1);
                    if (!validTag(tag) || stack.empty() || stack.back() != tag) return false;
                    stack.pop_back();
                } else {
                    // 添加新的开始标签
                    if (!validTag(tag)) return false;
                    stack.push_back(tag);
                }
            }
            i++;
        }
        // 栈为空表示所有标签都正确闭合
        return stack.empty();
    }
};

const string Solution::CDATA_BEGIN = "![CDATA[";
const string Solution::CDATA_END = "]]>";
