// 1169. Invalid Transactions
#include "common.h"
#include <sstream>
class Solution {
public:
    // 非法：金额 > 1000，或与同名其它交易时间差 <=60 且城市不同。
    // 仿 Python：按时间排序处理，维护每个 name 的历史列表，倒序回看近 60 分钟。
    vector<string> invalidTransactions(vector<string>& transactions) {
        struct T { string name, time, amount, city; };
        vector<T> ts;
        for (string& t : transactions) {
            stringstream ss(t);
            string a, b, c, d;
            getline(ss, a, ','); getline(ss, b, ','); getline(ss, c, ','); getline(ss, d, ',');
            ts.push_back({a, b, c, d});
        }
        vector<int> order(ts.size());
        iota(order.begin(), order.end(), 0);
        stable_sort(order.begin(), order.end(), [&](int i, int j) {
            return stoi(ts[i].time) < stoi(ts[j].time);
        });
        unordered_set<string> ret;
        unordered_map<string, vector<int>> last; // name -> 已处理交易索引
        for (int idx : order) {
            auto& cur = ts[idx];
            if (stoi(cur.amount) > 1000)
                ret.insert(cur.name + "," + cur.time + "," + cur.amount + "," + cur.city);
            if (last.count(cur.name)) {
                auto& v = last[cur.name];
                for (int t = (int)v.size() - 1; t >= 0; t--) {
                    auto& o = ts[v[t]];
                    if (stoi(cur.time) - stoi(o.time) > 60) break;
                    if (cur.city != o.city) {
                        ret.insert(cur.name + "," + o.time + "," + o.amount + "," + o.city);
                        ret.insert(cur.name + "," + cur.time + "," + cur.amount + "," + cur.city);
                    }
                }
                v.push_back(idx);
            } else {
                last[cur.name] = {idx};
            }
        }
        return vector<string>(ret.begin(), ret.end());
    }
};
