// 836. Rectangle Overlap
package sol

func isRectangleOverlap(rec1 []int, rec2 []int) bool {
    // 用 int64 防溢出（对齐 Python 无限精度）
    x1, y1, x2, y2 := int64(rec1[0]), int64(rec1[1]), int64(rec1[2]), int64(rec1[3])
    a1, b1, a2, b2 := int64(rec2[0]), int64(rec2[1]), int64(rec2[2]), int64(rec2[3])
    mx := func(p, q int64) int64 {
        if p > q {
            return p
        }
        return q
    }
    mn := func(p, q int64) int64 {
        if p < q {
            return p
        }
        return q
    }
    xo := (x2-x1)+(a2-a1) > mx(x2, a2)-mn(x1, a1)
    yo := (y2-y1)+(b2-b1) > mx(y2, b2)-mn(y1, b1)
    return xo && yo
}
