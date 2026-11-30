// 385. Mini Parser
#include "common.h"

// 单文件归档里自行定义最小 NestedInteger：children 用 shared_ptr 存储，
// 拷贝时共享底层 vector，从而复刻 Python 里 add 存引用、后续仍会改动的语义。
class NestedInteger {
public:
    NestedInteger() : isInt(false), num(0), node(make_shared<vector<NestedInteger>>()) {}
    NestedInteger(int x) : isInt(true), num(x), node(nullptr) {}
    void add(const NestedInteger& ni) { if (!isInt) node->push_back(ni); }
    bool isInteger() const { return isInt; }
    int getInteger() const { return num; }
    const vector<NestedInteger>& getList() const { return *node; }
private:
    bool isInt;
    int num;
    shared_ptr<vector<NestedInteger>> node;
};

class Solution {
public:
    // 栈式解析，忠实还原 Python：数字累加、逗号入栈顶、'[' 压新元素并挂父、']' 弹出。
    NestedInteger deserialize(string s) {
        vector<NestedInteger> st;
        string num;
        bool hasLast = false;
        NestedInteger last(0);
        for (char c : s) {
            if (isdigit((unsigned char)c) || c == '-') {
                num += c;
            } else if (c == ',' && !num.empty()) {
                st.back().add(NestedInteger(stoi(num)));
                num.clear();
            } else if (c == '[') {
                NestedInteger elem;
                if (!st.empty()) st.back().add(elem);
                st.push_back(elem);
            } else if (c == ']') {
                if (!num.empty()) { st.back().add(NestedInteger(stoi(num))); num.clear(); }
                last = st.back(); hasLast = true;
                st.pop_back();
            }
        }
        if (hasLast) return last;
        return NestedInteger(stoi(num));
    }
};
