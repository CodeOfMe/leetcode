// 935. Knight Dialer
#include "common.h"

class Solution {
public:
    int knightDialer(int n) {
        // 滚动数组，每步根据骑士跳更新各数字结尾的路径数
        long long x1=1,x2=1,x3=1,x4=1,x5=1,x6=1,x7=1,x8=1,x9=1,x0=1;
        long long MOD = 1000000007LL;
        for (int i = 1; i < n; i++) {
            long long nx1=(x6+x8)%MOD, nx2=(x7+x9)%MOD, nx3=(x4+x8)%MOD,
                      nx4=(x7+x9+x0)%MOD, nx5=0, nx6=(x1+x7+x0)%MOD,
                      nx7=(x2+x6)%MOD, nx8=(x1+x7)%MOD, nx9=(x2+x4)%MOD,
                      nx0=(x4+x6)%MOD;
            x1=nx1;x2=nx2;x3=nx3;x4=nx4;x5=nx5;x6=nx6;x7=nx7;x8=nx8;x9=nx9;x0=nx0;
        }
        long long s = ((((((((x1+x2)%MOD+x3)%MOD+x4)%MOD+x5)%MOD+x6)%MOD+x7)%MOD+x8)%MOD+x9)%MOD+x0)%MOD;
        return (int)s;
    }
};
