// 11. Container With Most Water
package sol

func maxArea(height []int) int {
    left, right, mx := 0, len(height)-1, 0
    for left < right {
        h := height[left]
        if height[right] < h {
            h = height[right]
        }
        area := (right - left) * h
        if area > mx {
            mx = area
        }
        if height[left] < height[right] {
            left++
        } else {
            right--
        }
    }
    return mx
}
