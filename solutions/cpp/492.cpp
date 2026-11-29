// 492. Construct the Rectangle
#include "common.h"
class Solution {
public:
    vector<int> constructRectangle(int area) {
        // 从平方根出发减小宽 w，直到整除 area，此时 l = area / w 最接近。
        int l = (int)sqrt((double)area);
        int w = (int)sqrt((double)area);
        while (l * w != area) {
            if (area % w == 0) l = area / w;
            else w -= 1;
        }
        return {l, w};
    }
};
