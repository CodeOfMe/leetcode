// 982. Triples with Bitwise AND Equal To Zero
package sol

func countTriplets(A []int) int {
    // 统计所有 a & b 的结果出现次数
    cnt := map[int]int{}
    for _, a := range A {
        for _, b := range A {
            cnt[a&b]++
        }
    }
    // 对每个 a 与每个出现过的 k，若 a & k == 0 则累加计数
    ans := 0
    for _, a := range A {
        for k, c := range cnt {
            if a&k == 0 {
                ans += c
            }
        }
    }
    return ans
}
