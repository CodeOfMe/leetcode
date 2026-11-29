// 621. Task Scheduler
#include "common.h"
class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        // 统计每个任务出现的次数并排序
        unordered_map<char, int> c;
        for (char t : tasks) c[t]++;
        vector<int> cnt;
        for (auto& kv : c) cnt.push_back(kv.second);
        sort(cnt.begin(), cnt.end());

        // 计算最大频率的任务的数量，并计算初始空闲槽数
        int idles = (cnt.back() - 1) * n;

        // 减去最小间隔中可以利用的最大空闲时间
        for (int i = 0; i < (int)cnt.size() - 1; i++)
            idles -= min(cnt[i], cnt.back() - 1);

        // 返回需要的空闲时间单位数量，考虑边界情况
        return (idles > 0) ? (idles + (int)tasks.size()) : (int)tasks.size();
    }
};
