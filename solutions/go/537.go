// 537. Complex Number Multiplication
package sol

import (
	"fmt"
	"strconv"
	"strings"
)

// 解析形如 "2+3i" 的复数：去末尾 'i'，按 '+' 分割取实部与虚部（虚部可带负号）。
func parseComplex(s string) (int, int) {
	t := s[:len(s)-1]
	pos := strings.Index(t, "+")
	re, _ := strconv.Atoi(t[:pos])
	im, _ := strconv.Atoi(t[pos+1:])
	return re, im
}

func complexNumberMultiply(num1 string, num2 string) string {
	ra, ia := parseComplex(num1)
	rb, ib := parseComplex(num2)
	real := ra*rb - ia*ib
	imag := ra*ib + rb*ia
	return fmt.Sprintf("%d+%di", real, imag)
}
