// 703. Kth Largest Element in a Stream
#include "common.h"
class KthLargest {
public:
    vector<int> pool;  // 小顶堆，维护前 k 大的元素
    int k;

    KthLargest(int k_, vector<int>& nums) : k(k_) {
        pool = nums;
        make_heap(pool.begin(), pool.end(), greater<int>());  // 小顶堆
        while ((int)pool.size() > k) {
            pop_heap(pool.begin(), pool.end(), greater<int>());
            pool.pop_back();
        }
    }

    int add(int val) {
        if ((int)pool.size() < k) {
            pool.push_back(val);
            push_heap(pool.begin(), pool.end(), greater<int>());
        } else if (!pool.empty() && val > pool.front()) {
            pop_heap(pool.begin(), pool.end(), greater<int>());
            pool.pop_back();
            pool.push_back(val);
            push_heap(pool.begin(), pool.end(), greater<int>());
        }
        return pool.front();
    }
};
