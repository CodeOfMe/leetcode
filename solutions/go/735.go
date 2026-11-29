// 735. Asteroid Collision
package sol

// asteroidCollision 使用栈来模拟小行星碰撞的过程。
func asteroidCollision(asteroids []int) []int {
	// 使用栈来模拟碰撞过程
	stack := []int{}

	for _, asteroid := range asteroids {
		// 将当前小行星加入栈中
		stack = append(stack, asteroid)

		// 只要栈中有两个元素且满足左正右负的情况，就进行碰撞检查
		for len(stack) > 1 && stack[len(stack)-2] > 0 && stack[len(stack)-1] < 0 {
			top := stack[len(stack)-1]
			prev := stack[len(stack)-2]
			if abs(top) > prev {
				// 如果右侧小行星的绝对值大于左侧，则移除左侧（右侧存活）
				stack = append(stack[:len(stack)-2], stack[len(stack)-1])
			} else if abs(top) == prev {
				// 两者大小相同，双双抵消，移除最后两个
				stack = stack[:len(stack)-2]
			} else {
				// 否则右侧小行星被摧毁
				stack = stack[:len(stack)-1]
			}
		}
	}

	return stack
}

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}
