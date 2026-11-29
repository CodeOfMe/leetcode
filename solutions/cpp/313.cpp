// 313. Super Ugly Number
#include "common.h"

class Solution {
public:
    // Faithful port of the heap solution: a min-heap stores candidates, a set marks used ones to dedupe
    // Python uses big ints natively and may exceed int range, so use long long here
    int nthSuperUglyNumber(int n, vector<int>& primes) {
        // Initialize the result (the first super ugly number is 1), the min-heap and the used set
        priority_queue<long long, vector<long long>, greater<long long>> heap;
        unordered_set<long long> used;
        long long num = 1;   // arr = [1]

        // Compute from the second super ugly number up to the n-th
        for (int i = 1; i < n; i++) {
            for (int p : primes) {
                long long new_num = (long long)p * num;   // Generate new super ugly numbers and push them
                if (!used.count(new_num)) {
                    heap.push(new_num);
                    used.insert(new_num);
                }
            }
            num = heap.top();   // Pop the minimum as the current super ugly number
            heap.pop();
        }
        return (int)num;        // The last element is the n-th super ugly number
    }
};
