// 268. Missing Number
package sol

// 等差数列求和减去实际求和，差值即缺失的数字
func missingNumber(nums []int) int {
    n := len(nums)
    totalSum := n * (n + 1) / 2 // 0..n 的总和
    actualSum := 0
    for _, x := range nums {
        actualSum += x
    }
    return totalSum - actualSum
}
