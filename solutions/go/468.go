// 468. Validate IP Address
package sol

import "strings"

// 按分隔符切分，保留空片段（与 Python split 行为一致）
func split(s string, delim byte) []string {
	return strings.Split(s, string(delim))
}

func isDigit(c byte) bool { return c >= '0' && c <= '9' }
func isHex(c byte) bool {
	return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')
}

// IPv4 片段：首字符为数字，整体可解析为 <256 的整数，且无前导零（除非就是 "0"）
func validV4(num string) bool {
	if len(num) == 0 {
		return false
	}
	if !isDigit(num[0]) {
		return false
	}
	val := 0
	for i := 0; i < len(num); i++ {
		if !isDigit(num[i]) {
			return false
		}
		val = val*10 + int(num[i]-'0')
		if val >= 256 {
			return false
		}
	}
	// 以 '0' 开头但不等于 "0" 视为无效
	if num[0] == '0' && num != "0" {
		return false
	}
	return true
}

// IPv6 片段：首字符为十六进制，整体可解析为 [0,65536) 的十六进制整数，长度 <= 4
func validV6(num string) bool {
	if len(num) == 0 {
		return false
	}
	if !isHex(num[0]) {
		return false
	}
	if len(num) > 4 {
		return false
	}
	val := 0
	for i := 0; i < len(num); i++ {
		c := num[i]
		var d int
		switch {
		case c >= '0' && c <= '9':
			d = int(c - '0')
		case c >= 'a' && c <= 'f':
			d = int(c-'a') + 10
		case c >= 'A' && c <= 'F':
			d = int(c-'A') + 10
		default:
			return false
		}
		val = val*16 + d
	}
	return val >= 0 && val < 65536
}

func validIPAddress(IP string) string {
	ip4 := split(IP, '.')
	if len(ip4) == 4 {
		for _, num := range ip4 {
			if !validV4(num) {
				return "Neither"
			}
		}
		return "IPv4"
	}
	ip6 := split(IP, ':')
	if len(ip6) == 8 {
		for _, num := range ip6 {
			if !validV6(num) {
				return "Neither"
			}
		}
		return "IPv6"
	}
	return "Neither"
}
