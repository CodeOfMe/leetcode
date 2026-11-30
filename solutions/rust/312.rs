// 312. Burst Balloons
impl Solution {
    // Interval DP: the maximum coins from bursting all balloons strictly between l and r.
    // The memo table and the expanded array are passed around by reference (no globals in Rust).
    fn dfs(nums: &[i32], memo: &mut Vec<Vec<i32>>, l: usize, r: usize) -> i32 {
        // Base case: with only two elements there is no balloon to burst
        if r - l == 1 {
            return 0;
        }

        // If the subproblem hasn't been solved, try all possible pivot points and record into the memo
        if memo[l][r] == -1 {
            let mut best = 0;
            for i in (l + 1)..r {
                let val = nums[l] * nums[i] * nums[r]
                    + Self::dfs(nums, memo, l, i)
                    + Self::dfs(nums, memo, i, r);
                if val > best {
                    best = val;
                }
            }
            memo[l][r] = best;
        }
        memo[l][r]
    }

    pub fn max_coins(nums: Vec<i32>) -> i32 {
        // Initialize the memo and the expanded array: pad 1 at both ends and remove 0s
        let mut arr: Vec<i32> = vec![1];
        for &x in &nums {
            if x != 0 {
                arr.push(x);
            }
        }
        arr.push(1);
        let n = arr.len();
        let mut memo = vec![vec![-1; n]; n];

        // Call DFS to enumerate all cases of bursting from the first balloon to the last
        Self::dfs(&arr, &mut memo, 0, n - 1)
    }
}
