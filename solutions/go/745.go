// 745. Prefix and Suffix Search
package sol

// 为每个单词记录它所有前缀与后缀对应的单词集合，以及单词到索引的映射。
// f(prefix,suffix) 取前缀集合与后缀集合的交集，返回其中最大的索引（无则 -1）。
type WordFilter struct {
    prefixes  map[string]map[string]bool
    suffixes  map[string]map[string]bool
    indexMap  map[string]int
}

func Constructor745(words []string) WordFilter {
    wf := WordFilter{
        prefixes: map[string]map[string]bool{},
        suffixes: map[string]map[string]bool{},
        indexMap: map[string]int{},
    }
    for i, w := range words {
        wf.indexMap[w] = i // 记录每个单词的索引
        addSet(wf.prefixes, "", w)
        addSet(wf.suffixes, "", w)
        for k := 1; k <= len(w); k++ {
            addSet(wf.prefixes, w[:k], w)        // 每个前缀
            addSet(wf.suffixes, w[len(w)-k:], w) // 每个后缀
        }
    }
    return wf
}

func addSet(m map[string]map[string]bool, key, w string) {
    if m[key] == nil {
        m[key] = map[string]bool{}
    }
    m[key][w] = true
}

func (wf WordFilter) F(prefix, suffix string) int {
    ps := wf.prefixes[prefix]
    ss := wf.suffixes[suffix]
    best := -1
    for c := range ps {
        if ss[c] {
            if wf.indexMap[c] > best {
                best = wf.indexMap[c]
            }
        }
    }
    return best
}
