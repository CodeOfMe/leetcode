// 167. Two Sum II - Input Array Is Sorted
package sol

// twoSum 双指针法：left 从数组开头出发，right 从数组末尾出发，根据两数之和与目标值的关系调整指针。返回 1-based 索引。
func twoSum(numbers []int, target int) []int {
    n := len(numbers)
    left := numbers[0]        // 左指针指向第一个元素
    right := numbers[n-1]     // 右指针指向最后一个元素
    i, j := 0, 0              // 分别记录左右指针对应的索引偏移
    for {
        currentSum := left + right
        if currentSum > target { // 当前和大于目标值，右指针左移
            j++
            right = numbers[n-1-j]
        } else if currentSum < target { // 当前和小于目标值，左指针右移
            i++
            left = numbers[i]
        } else { // 找到正确解，返回 1-based 索引
            return []int{i + 1, n - j}
        }
    }
}
