// 901. Online Stock Span
#include "common.h"
class StockSpanner {
public:
    vector<int> arr;            // 价格序列
    vector<int> res;            // 对应权重（跨度）

    StockSpanner() {}

    int next(int price) {
        if (!arr.empty() && arr.back() > price) {
            res.push_back(1);                            // 前一日更贵，跨度为 1
        } else {
            int i = (int)arr.size() - 1;
            while (i >= 0) {
                if (arr[i] <= price && res[i]) i -= res[i];  // 跳过可合并的前段
                else break;
            }
            res.push_back((int)arr.size() - i);
        }
        arr.push_back(price);
        return res.back();
    }
};
