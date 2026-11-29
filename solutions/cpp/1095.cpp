// 1095. Find in Mountain Array
#include "common.h"

// MountainArray 的 API 接口（题面提供，这里给出最小自洽定义以便单文件编译）。
class MountainArray {
public:
    virtual int get(int index) = 0;
    virtual int length() = 0;
};

class Solution {
public:
    // 先二分找到峰值 pivot，再在左侧升序段、右侧降序段分别二分查找 target。
    int findInMountainArray(int target, MountainArray& mountainArr) {
        int len = mountainArr.length();

        // 找峰值
        int l = 0, r = len - 1, pivot = 0;
        while (l <= r) {
            int mid = (l + r) / 2;
            int md = mountainArr.get(mid);
            // 中间点的左右值，判断是否为峰值点
            if (mid && mountainArr.get(mid - 1) < md && md > mountainArr.get(mid + 1)) {
                pivot = mid;
                break;
            } else if (md < mountainArr.get(mid + 1)) { // 右侧递增
                l = mid + 1;
            } else { // 左侧递减
                r = mid - 1;
            }
        }

        // 在左侧升序部分查找目标值
        l = 0; r = pivot;
        while (l <= r) {
            int mid = (l + r) / 2;
            int md = mountainArr.get(mid);
            if (md == target) return mid;       // 找到目标值，返回索引
            else if (md < target) l = mid + 1;  // 目标在右侧
            else r = mid - 1;                   // 目标在左侧
        }

        // 在右侧递减部分查找目标值
        l = pivot; r = len - 1;
        while (l <= r) {
            int mid = (l + r) / 2;
            int md = mountainArr.get(mid);
            if (md == target) return mid;       // 找到目标值，返回索引
            else if (md > target) r = mid - 1;  // 目标在左侧
            else l = mid + 1;                   // 目标在右侧
        }

        return -1; // 没找到目标值
    }
};
