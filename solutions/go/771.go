// 771. Jewels and Stones
package sol

func numJewelsInStones(jewels string, stones string) int {
    sj := map[byte]bool{}
    for i := 0; i < len(jewels); i++ {
        sj[jewels[i]] = true
    }
    cnt := 0
    for i := 0; i < len(stones); i++ {
        if sj[stones[i]] {
            cnt++
        }
    }
    return cnt
}
