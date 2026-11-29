// 611. Triangle Number
package sol

import "sort"

func triangleNumber(nums []int) int {
    res := 0
    n := len(nums)
    sort.Ints(nums)   // 对输入数组进行排序，便于后续操作

    // 从右向左遍历，减少不必要的计算
    for i := n - 1; i > 1; i-- {
        j, k := i-1, 0   // 定义双指针 j 和 k
        for k < j {      // 当 j > k 时继续循环
            if nums[j]+nums[k] > nums[i] {   // 判断是否能构成三角形
                res += (j - k)   // 满足条件则计算个数并累加
                j--              // 更新指针位置
            } else {
                k++              // 移动左指针，寻找可能的组合
            }
        }
    }
    return res
}
