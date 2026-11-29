// 900. RLE Iterator
#include "common.h"
class RLEIterator {
public:
    deque<int> it;            // 压缩序列的逆序，从末尾取 (count, value) 对
    int last = -1;

    RLEIterator(vector<int>& A) {
        // 与 Python A[::-1] 对齐：让末尾（back）是 A[0]，即第一段的 count
        for (int i = (int)A.size() - 1; i >= 0; i--) it.push_back(A[i]);
    }

    int next(int n) {
        while (!it.empty() && it.back() <= n) {
            if (it.back()) last = it[it.size() - 2];      // 数量>0 时记录值
            n -= it.back(); it.pop_back();               // 减去数量
            it.pop_back();                               // 删除数量
        }
        if (n && !it.empty()) {
            it[it.size() - 1] -= n;                       // 扣除剩余解压次数
            last = it[it.size() - 2];
        }
        return it.empty() ? -1 : last;
    }
};
