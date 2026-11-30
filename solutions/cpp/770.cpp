// 770. Basic Calculator IV
#include "common.h"
class Solution {
public:
    // 项 Term: 变量名列表(升序) + 系数。多项式是有序项序列(长度降序、同长字典序升序)。
    using Term = pair<vector<string>, int>;
    using Poly = vector<Term>;
    unordered_map<string, int> d;
    vector<string> ts;
    int idx = 0;

    static bool before(const vector<string>& a, const vector<string>& b) {
        if (a.size() > b.size()) return true;
        if (a.size() < b.size()) return false;
        return a < b;
    }
    Poly add(const Poly& p, const Poly& q) {
        Poly r;
        int i = 0, j = 0;
        while (i < (int)p.size() && j < (int)q.size()) {
            if (p[i].first == q[j].first) {
                if (p[i].second + q[j].second != 0)
                    r.push_back({p[i].first, p[i].second + q[j].second});
                i++; j++;
            } else if (before(p[i].first, q[j].first)) { r.push_back(p[i]); i++; }
            else { r.push_back(q[j]); j++; }
        }
        while (i < (int)p.size()) { r.push_back(p[i]); i++; }
        while (j < (int)q.size()) { r.push_back(q[j]); j++; }
        return r;
    }
    Poly neg(const Poly& p) {
        Poly r;
        for (auto& t : p) r.push_back({t.first, -t.second});
        return r;
    }
    Poly sub(const Poly& p, const Poly& q) { return add(p, neg(q)); }
    Poly mult(const Poly& p, const Poly& q) {
        Poly r;
        for (auto& t : p)
            for (auto& u : q) {
                vector<string> v = t.first;
                v.insert(v.end(), u.first.begin(), u.first.end());
                sort(v.begin(), v.end());
                Poly one = {{v, t.second * u.second}};
                r = add(r, one);
            }
        return r;
    }
    int prec(const string& c) {
        if (c == ")") return 0;
        if (c == "+" || c == "-") return 1;
        return 2;
    }
    Poly expr(int p) {
        Poly v;
        if (ts[idx] == "(") { idx++; v = expr(0); idx++; }
        else if (ts[idx] == "-") { idx++; v = neg(expr(3)); }
        else if (isdigit(ts[idx][0])) {
            int val = stoi(ts[idx]);
            if (val != 0) v = {{vector<string>{}, val}};
        } else {
            auto it = d.find(ts[idx]);
            if (it != d.end()) { if (it->second != 0) v = {{vector<string>{}, it->second}}; }
            else v = {{vector<string>{ts[idx]}, 1}};
        }
        while (idx < (int)ts.size() - 2 && prec(ts[idx + 1]) > p) {
            string op = ts[idx + 1];
            idx += 2;
            Poly v2 = expr(prec(op));
            if (op == "+") v = add(v, v2);
            else if (op == "-") v = sub(v, v2);
            else if (op == "*") v = mult(v, v2);
        }
        return v;
    }

    vector<string> basicCalculatorIV(string s, vector<string>& evalvars, vector<int>& evalints) {
        s.erase(remove(s.begin(), s.end(), ' '), s.end());
        for (int i = 0; i < (int)evalvars.size(); i++) d[evalvars[i]] = evalints[i];
        // 模拟 re.findall(r'\d+|[-()+*]|[^-()+*]+')
        for (int i = 0; i < (int)s.size(); ) {
            char c = s[i];
            if (isdigit((unsigned char)c)) {
                int a = i; while (i < (int)s.size() && isdigit((unsigned char)s[i])) i++;
                ts.push_back(s.substr(a, i - a));
            } else if (c == '-' || c == '(' || c == ')' || c == '+' || c == '*') {
                ts.push_back(string(1, c)); i++;
            } else {
                int a = i;
                while (i < (int)s.size() && !isdigit((unsigned char)s[i]) &&
                       c != '-' && c != '(' && c != ')' && c != '+' && c != '*') {
                    i++; c = s[i];
                }
                ts.push_back(s.substr(a, i - a));
            }
        }
        idx = 0;
        Poly res = expr(3);
        string full;
        for (auto& t : res) {
            string name;
            for (int k = (int)t.first.size() - 1; k >= 0; k--) {
                if (k != (int)t.first.size() - 1) name += "*";
                name += t.first[k];
            }
            full += to_string(t.second) + " * " + name;
        }
        string trimmed = full.substr(full.find_first_not_of("+ "));
        size_t endp = trimmed.find_last_not_of("+ ");
        if (endp != string::npos) trimmed = trimmed.substr(0, endp + 1);
        return {trimmed};
    }
};
