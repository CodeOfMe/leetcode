// 312. Burst Balloons
package sol

var memo312 [][]int

// Interval DP: the maximum coins from bursting all balloons strictly between l and r
func dfs312(nums []int, l, r int) int {
    // Base case: with only two elements there is no balloon to burst
    if r-l == 1 {
        return 0
    }

    // If the subproblem hasn't been solved, try all possible pivot points and record into the memo
    if memo312[l][r] == -1 {
        best := 0
        for i := l + 1; i < r; i++ {
            val := nums[l]*nums[i]*nums[r] + dfs312(nums, l, i) + dfs312(nums, i, r)
            if val > best {
                best = val
            }
        }
        memo312[l][r] = best
    }
    return memo312[l][r]
}

func maxCoins(nums []int) int {
    // Initialize the memo and the expanded array: pad 1 at both ends and remove 0s
    arr := []int{1}
    for _, x := range nums {
        if x != 0 {
            arr = append(arr, x)
        }
    }
    arr = append(arr, 1)
    n := len(arr)
    memo312 = make([][]int, n)
    for i := range memo312 {
        memo312[i] = make([]int, n)
        for j := range memo312[i] {
            memo312[i][j] = -1
        }
    }

    // Call DFS to enumerate all cases of bursting from the first balloon to the last
    return dfs312(arr, 0, n-1)
}
