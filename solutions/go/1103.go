// 1103. Distribute Candies Among People
package sol

// distributeCandies 依次给人数循环发糖，每次比上次多发一颗，直到发完。
func distributeCandies(candies int, num_people int) []int {
    res := make([]int, num_people)

    i := 0
    for candies > 0 {
        give := i + 1
        if candies < give {
            give = candies
        }
        res[i%num_people] += give
        i++
        candies -= give
    }
    return res
}
