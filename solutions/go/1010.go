// 1010. Pairs of Songs With Total Durations Divisible by 60
package sol

// numPairsDivisibleBy60 计数配对，mod[60] 复用为答案（对应 Python mod[-1]）。
func numPairsDivisibleBy60(time []int) int {
    mod := make([]int, 61)
    for _, t := range time {
        r := t % 60
        need := (60 - r) % 60
        mod[60] += mod[need]
        mod[r]++
    }
    return mod[60]
}
