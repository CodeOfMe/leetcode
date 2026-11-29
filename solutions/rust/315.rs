// 315. Count of Smaller Numbers After Self
impl Solution {
    // Faithful port of the bisect solution: keep a sorted Vec r, insert from right to left,
    // and the insertion position is the count of seen (right-side) values smaller than it. O(n^2).
    pub fn count_smaller(mut nums: Vec<i32>) -> Vec<i32> {
        let mut r: Vec<i32> = Vec::new(); // Sorted vec of seen values
        // Traverse from back to front, keeping relative order during insertion sort
        for i in (0..nums.len()).rev() {
            // bisect_left: partition_point finds the insertion point of nums[i]
            let pos = r.partition_point(|&x| x < nums[i]);
            // bisect.insort: insert at that position
            r.insert(pos, nums[i]);
            // The new position index is the count of elements smaller than the current one
            nums[i] = pos as i32;
        }
        nums
    }
}
