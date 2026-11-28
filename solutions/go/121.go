// 121. Best Time to Buy and Sell Stock
package sol

func maxProfit(prices []int) int {
    best, lowest := 0, 1<<31-1
    for _, p := range prices {
        if p < lowest {
            lowest = p
        } else if p-lowest > best {
            best = p - lowest
        }
    }
    return best
}
