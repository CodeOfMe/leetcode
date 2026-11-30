// 393. UTF-8 Validation
package sol

import "strings"

func validUtf8(data []int) bool {
	// 将整数转换为 8 位二进制字符串，反转后方便从高位（原始顺序）开始处理
	bytes := make([]string, 0, len(data))
	for i := len(data) - 1; i >= 0; i-- {
		seq := data[i]
		b := make([]byte, 8)
		for bit := 7; bit >= 0; bit-- {
			if (seq>>bit)&1 == 1 {
				b[7-bit] = '1'
			} else {
				b[7-bit] = '0'
			}
		}
		bytes = append(bytes, string(b))
	}

	// 检查剩余数据是否足够，且后续 i 个字节都是延续字节（以 "10" 开头）
	rest := func(i int) bool {
		if len(bytes) < i {
			return false
		}
		for k := 0; k < i; k++ {
			s := bytes[len(bytes)-1]
			bytes = bytes[:len(bytes)-1]
			if !strings.HasPrefix(s, "10") {
				return false
			}
		}
		return true
	}

	for len(bytes) > 0 {
		seq := bytes[len(bytes)-1]
		bytes = bytes[:len(bytes)-1]

		// 单字节情况：以 '0' 开头的二进制串直接跳过
		if strings.HasPrefix(seq, "0") {
			continue
		} else if strings.HasPrefix(seq, "110") {
			// 两字节序列：前缀为 "110"
			if !rest(1) {
				return false
			}
		} else if strings.HasPrefix(seq, "1110") {
			// 三字节序列：前缀为 "1110"
			if !rest(2) {
				return false
			}
		} else if strings.HasPrefix(seq, "11110") {
			// 四字节序列：前缀为 "11110"
			if !rest(3) {
				return false
			}
		} else {
			return false
		}
	}
	return true
}
