// 855. Exam Room
#include "common.h"

// 用有序 vector 维护已占座位（保持升序），seat 时线性扫描找最大间隔位置
class ExamRoom {
    vector<int> seated;
    int n;
public:
    ExamRoom(int n) : n(n - 1) {}

    int seat() {
        if (seated.empty()) {
            seated.push_back(0);
            return 0;
        }
        int mx = 0, ind = 0;
        // 遍历相邻已占座位，找中间空位的最大距离
        for (int i = 1; i < (int)seated.size(); i++) {
            int l = seated[i - 1], r = seated[i];
            if ((r - l) / 2 > mx) {
                mx = (r - l) / 2;
                ind = l + mx;
            }
        }
        // 检查右端空位
        if (seated.back() != n && n - seated.back() > mx) {
            mx = n - seated.back();
            ind = n;
        }
        // 检查左端空位
        if (seated[0] >= mx) {
            mx = seated[0];
            ind = 0;
        }
        (void)mx;
        // 插入并保持升序（等价于 Python 的 append + sort）
        seated.insert(upper_bound(seated.begin(), seated.end(), ind), ind);
        return ind;
    }

    void leave(int p) {
        seated.erase(find(seated.begin(), seated.end(), p));
    }
};
