// 775. Global and Local Inversions
package sol

func isIdealPermutation(nums []int) bool {
    for i, num := range nums {
        if !(i-1 <= num && num <= i+1) {
            return false
        }
    }
    return true
}
