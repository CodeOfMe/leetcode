// 443. String Compression
package sol

import "strconv"

// 在位置 i 插入 d 中的字节，返回新切片。
func insertAt(buf []byte, i int, d []byte) []byte {
    res := make([]byte, 0, len(buf)+len(d))
    res = append(res, buf[:i]...)
    res = append(res, d...)
    res = append(res, buf[i:]...)
    return res
}

// 忠实还原 Python：用可增长切片模拟 pop / 插入 / 追加。
// 遇到不同字符时把 count 的各位数字插入到位置 i；遇到相同字符则移除当前字符并累加 count；
// 末尾相同字符则移除后追加 count+1 的数字。最后写回 chars 并返回压缩后的长度。
func compress(chars []byte) int {
    buf := make([]byte, len(chars))
    copy(buf, chars)
    curr := buf[0]
    count := 1
    i := 1
    for i < len(buf) {
        if buf[i] != curr {
            curr = buf[i]
            if count > 1 {
                d := []byte(strconv.Itoa(count))
                buf = insertAt(buf, i, d) // 在位置 i 插入数字
                i += len(d)               // 跳过已添加的计数字符
            }
        } else {
            if i == len(buf)-1 {
                buf = buf[:len(buf)-1] // 移除最后一个相同字符
                buf = append(buf, []byte(strconv.Itoa(count+1))...) // 追加数字
                break
            }
            buf = append(buf[:i], buf[i+1:]...) // 移除当前字符
            count++
        }
        i++
    }
    copy(chars, buf)
    return len(buf)
}
