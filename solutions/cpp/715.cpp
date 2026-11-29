// 715. Range Module
#include "common.h"
class RangeModule {
    vector<int> _X;   // 存储成对的边界标记点
    // bisect_left / bisect_right
    static int bl(const vector<int>& x, int v) { return lower_bound(x.begin(), x.end(), v) - x.begin(); }
    static int br(const vector<int>& x, int v) { return upper_bound(x.begin(), x.end(), v) - x.begin(); }
public:
    RangeModule() {}

    // 添加范围 [left, right)
    void addRange(int left, int right) {
        int i = bl(_X, left), j = br(_X, right);
        vector<int> add;
        if (i % 2 == 0) add.push_back(left);
        if (j % 2 == 0) add.push_back(right);
        _X.erase(_X.begin() + i, _X.begin() + j);
        _X.insert(_X.begin() + i, add.begin(), add.end());
    }

    // 查询 [left, right) 是否全部被覆盖
    bool queryRange(int left, int right) {
        int i = br(_X, left), j = bl(_X, right);
        return i == j && i % 2 == 1;
    }

    // 移除范围 [left, right)
    void removeRange(int left, int right) {
        int i = bl(_X, left), j = br(_X, right);
        vector<int> add;
        if (i % 2 == 1) add.push_back(left);
        if (j % 2 == 1) add.push_back(right);
        _X.erase(_X.begin() + i, _X.begin() + j);
        _X.insert(_X.begin() + i, add.begin(), add.end());
    }
};
