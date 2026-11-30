// 391. Perfect Rectangle
package sol

// 用 map 统计每个角点出现次数（key = y 左移 32 位拼上无符号 x）。完全覆盖时，
// 最终只应剩四个外角各出现一次，其余内点出现 2 或 4 次，且总面积等于大矩形面积。
func isRectangleCover(rectangles [][]int) bool {
    key := func(x, y int) int64 {
        return int64(y)<<32 | int64(uint32(x))
    }
    cnt := map[int64]int{}
    var x1, y1 int64 = 1<<62, 1<<62
    var x2, y2 int64 = -(1 << 62), -(1 << 62)
    var area int64 = 0
    for _, r := range rectangles {
        a, b, c, d := int64(r[0]), int64(r[1]), int64(r[2]), int64(r[3])
        cnt[key(int(a), int(b))]++
        cnt[key(int(a), int(d))]++
        cnt[key(int(c), int(d))]++
        cnt[key(int(c), int(b))]++
        if a < x1 { x1 = a }
        if b < y1 { y1 = b }
        if c > x2 { x2 = c }
        if d > y2 { y2 = d }
        area += (c - a) * (d - b)
    }
    corners := []int64{key(int(x1), int(y1)), key(int(x1), int(y2)),
        key(int(x2), int(y2)), key(int(x2), int(y1))}
    for _, k := range corners {
        if cnt[k] != 1 {
            return false
        }
        delete(cnt, k)
    }
    for _, v := range cnt {
        if v != 2 && v != 4 {
            return false
        }
    }
    return area == (x2-x1)*(y2-y1)
}
