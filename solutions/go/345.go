// 345. Reverse Vowels of a String
package sol

func isVowel345(c byte) bool {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
        c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U'
}

// 只翻转字符串中元音字母的相对顺序
func reverseVowels345(s string) string {
    // 收集所有元音到 r
    var r []byte
    for i := 0; i < len(s); i++ {
        if isVowel345(s[i]) {
            r = append(r, s[i])
        }
    }
    // 遇到元音则从 r 末尾弹出替换（栈式），非元音保持
    top := len(r) - 1
    out := make([]byte, len(s))
    for i := 0; i < len(s); i++ {
        if isVowel345(s[i]) {
            out[i] = r[top]
            top--
        } else {
            out[i] = s[i]
        }
    }
    return string(out)
}
