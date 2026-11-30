// 810. Chalkboard Xor Game
package sol

func xorGame(nums []int) bool {
    xr := 0
    for _, i := range nums {
        xr ^= i
    }
    return xr == 0 || len(nums)%2 == 0
}
