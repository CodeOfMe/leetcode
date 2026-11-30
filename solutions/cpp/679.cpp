// 679. 24 Game
#include "common.h"
#include <cmath>

// 忠实还原 Python 的 BFS：状态数组 a，a[0]=group1（NAN 表示 None），a[1]=group2，a[2..]=rest。
class Solution {
public:
    bool judgePoint24(vector<int>& nums) {
        int n = nums.size();
        vector<vector<double>> q;
        for (int i = 0; i < n; i++) {
            vector<double> a(n + 1);
            a[0] = NAN;
            a[1] = nums[i];
            int k = 2;
            for (int j = 0; j < n; j++) if (j != i) a[k++] = nums[j];
            q.push_back(a);
        }
        while (!q.empty()) {
            vector<vector<double>> newq;
            for (auto& a : q) {
                int total = (int)a.size(), r = total - 2;
                double g1 = a[0], g2 = a[1];
                bool has1 = !std::isnan(g1);
                if (r == 0) {
                    if (has1 && g1 != 0.0) {
                        double cands[4] = {g1 + g2, g1 - g2, g1 * g2, (g2 != 0.0) ? g1 / g2 : 0.0};
                        for (double res : cands) if (res >= 23.999 && res <= 24.0001) return true;
                    }
                    if ((!has1 || g1 == 0.0) && g2 >= 23.999 && g2 <= 24.0001) return true;
                }
                for (int i = 0; i < r; i++) {
                    double ri = a[2 + i];
                    double ng2[5] = {g2 + ri, g2 - ri, ri - g2, g2 * ri, g2 / ri};
                    for (double v : ng2) {
                        vector<double> b(total - 1); b[0] = g1; b[1] = v;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        newq.push_back(b);
                    }
                    if (g2 != 0.0) {
                        vector<double> b(total - 1); b[0] = g1; b[1] = ri / g2;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        newq.push_back(b);
                    }
                    if (has1) {
                        double ng1[3] = {g1 + g2, g1 - g2, g1 * g2};
                        for (double v : ng1) {
                            vector<double> b(total - 1); b[0] = v; b[1] = ri;
                            int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                            newq.push_back(b);
                        }
                        if (g2 != 0.0) {
                            vector<double> b(total - 1); b[0] = g1 / g2; b[1] = ri;
                            int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                            newq.push_back(b);
                        }
                    } else {
                        vector<double> b(total - 1); b[0] = g2; b[1] = ri;
                        int k = 2; for (int j = 0; j < r; j++) if (j != i) b[k++] = a[2 + j];
                        newq.push_back(b);
                    }
                }
            }
            q = newq;
        }
        return false;
    }
};
