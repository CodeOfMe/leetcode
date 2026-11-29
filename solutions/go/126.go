// 126. Word Ladder II
package sol

// 逐层 BFS 扩展路径：layer 记录每个单词对应的所有到达路径，
// 整层访问完后把该层单词从词表移除，保证只产生最短路径。
func findLadders(beginWord string, endWord string, wordList []string) [][]string {
    words := map[string]bool{}
    for _, w := range wordList {
        words[w] = true
    }
    res := [][]string{}
    if !words[endWord] {
        return res
    }

    layer := map[string][][]string{beginWord: {{beginWord}}}

    for len(layer) > 0 {
        newlayer := map[string][][]string{}
        for w, paths := range layer {
            if w == endWord {
                res = append(res, paths...)
                continue
            }
            b := []byte(w)
            for i := range b {
                old := b[i]
                for c := byte('a'); c <= 'z'; c++ {
                    if c == old {
                        continue
                    }
                    b[i] = c
                    nw := string(b)
                    if words[nw] {
                        for _, p := range paths {
                            np := append(append([]string{}, p...), nw)
                            newlayer[nw] = append(newlayer[nw], np)
                        }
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
    return res
}
