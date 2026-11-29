// 127. Word Ladder
package sol

// 逐层 BFS 求最短转换序列长度：每层尝试所有单字母替换，
// 命中 endWord 时返回路径长度；整层访问后从词表移除已见单词。
func ladderLength(beginWord string, endWord string, wordList []string) int {
    words := map[string]bool{}
    for _, w := range wordList {
        words[w] = true
    }
    if !words[endWord] {
        return 0
    }

    layer := map[string]bool{beginWord: true}
    dist := 1
    for len(layer) > 0 {
        dist++
        newlayer := map[string]bool{}
        for w := range layer {
            b := []byte(w)
            for i := range b {
                old := b[i]
                for c := byte('a'); c <= 'z'; c++ {
                    if c == old {
                        continue
                    }
                    b[i] = c
                    nw := string(b)
                    if nw == endWord {
                        return dist
                    }
                    if words[nw] {
                        newlayer[nw] = true
                    }
                }
                b[i] = old
            }
        }
        // 移除已访问的单词
        for w := range newlayer {
            delete(words, w)
        }
        layer = newlayer
    }
    return 0
}
