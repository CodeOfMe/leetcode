// 676. Implement Magic Dictionary
package sol

import "fmt"

// MagicDictionary 用 varmap 记录 (位置i, 变形串) -> 出现过的字符集合(bitmask)
type MagicDictionary struct {
    varmap map[string]int
}

func Constructor() MagicDictionary {
    return MagicDictionary{varmap: map[string]int{}}
}

func mdKey(i int, s string) string {
    return fmt.Sprintf("%d#%s", i, s)
}

func (this *MagicDictionary) BuildDict(dictionary []string) {
    for _, word := range dictionary {
        w := []byte(word)
        for i := 0; i < len(w); i++ {
            save := w[i]
            w[i] = 0
            this.varmap[mdKey(i, string(w))] |= 1 << (save - 'a')
            w[i] = save
        }
    }
}

func (this *MagicDictionary) Search(word string) bool {
    w := []byte(word)
    for i := 0; i < len(w); i++ {
        save := w[i]
        w[i] = 0
        if m, ok := this.varmap[mdKey(i, string(w))]; ok {
            if m&^(1<<(save-'a')) != 0 {
                return true
            }
        }
        w[i] = save
    }
    return false
}
