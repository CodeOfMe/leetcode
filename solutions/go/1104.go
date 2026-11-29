// 1104. Path In Zigzag Labelled Binary Tree
package sol

import "math"

// pathInZigZagTree 利用之字形树的对称性，从 label 反推父节点直到根。
func pathInZigZagTree(label int) []int {
    res := []int{label}
    for label != 1 {
        // 当前层（从 0 计），通过以 2 为底的对数得到
        d := int(math.Log2(float64(label)))
        // 之字形排列下，该层相对左起镜像位置的偏移
        offset := int(math.Pow(2, float64(d+1))) - label - 1
        // 由镜像还原为标准完全二叉树位置后再除以 2 得到父节点
        label = (int(math.Pow(2, float64(d))) + offset) / 2
        res = append([]int{label}, res...)
    }
    return res
}
