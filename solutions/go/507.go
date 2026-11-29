// 507. Perfect Number
package sol

func checkPerfectNumber(num int) bool {
    // 只枚举到 sqrt(num)，成对累加因子 div 与 num/div；div>2 排除退化情况。
    sm, div := 1, 2
    for div*div <= num {
        if num%div == 0 {
            sm += div + num/div
        }
        div++
    }
    return sm == num && div > 2
}
