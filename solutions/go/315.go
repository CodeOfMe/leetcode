// 315. Count of Smaller Numbers After Self
package sol

import "sort"

// Faithful port of the bisect solution: keep a sorted slice r, insert from right to left,
// and the insertion position is the count of seen (right-side) values smaller than it. O(n^2).
func countSmaller(nums []int) []int {
    r := []int{} // Sorted slice of seen values
    // Traverse from back to front, keeping relative order during insertion sort
    for i := len(nums) - 1; i >= 0; i-- {
        // bisect.insort: sort.Search finds the insertion point of nums[i] (equivalent to bisect_left)
        pos := sort.SearchInts(r, nums[i])
        r = append(r, 0)
        copy(r[pos+1:], r[pos:])
        r[pos] = nums[i]
        // bisect_left: the new position index is the count of smaller elements
        nums[i] = pos
    }
    return nums
}
