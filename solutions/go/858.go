// 858. Mirror Reflection
package sol

// 模拟光束在镜子上的反射路径，返回光束最终所在的角编号（0、1 或 2）
func mirrorReflection(p int, q int) int {
    side, up, h := 2, 1, 0 // side 水平方向位置，up 垂直方向，h 当前高度
    for {
        h += q * up            // 更新光束高度
        side = (side + 1) % 2  // 水平方向翻转
        if side == 0 {
            side += 2          // 回到最左面时恢复初始状态
        }
        if h < 0 {
            h = -h             // 碰到底边，翻转垂直方向
            up = -up
        } else if h > p {
            h = p - (h - p)    // 碰到上边，调整高度并翻转方向
            up = -up
        }
        if h%p == 0 { // 到达底部或顶部
            if h != 0 {
                return side
            }
            return 0
        }
    }
}
