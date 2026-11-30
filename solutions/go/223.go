// 223. Rectangle Area
package sol

// 计算两个矩形的总面积减去重叠部分面积
func computeArea(ax1 int, ay1 int, ax2 int, ay2 int, bx1 int, by1 int, bx2 int, by2 int) int {
	// 计算每个矩形的宽度和高度
	widthA := abs(ax1 - ax2)
	heightA := abs(ay1 - ay2)
	widthB := abs(bx1 - bx2)
	heightB := abs(by1 - by2)

	// 计算重叠部分的宽度和高度
	overlapWidth := max(min(ax2, bx2)-max(ax1, bx1), 0)
	overlapHeight := max(min(ay2, by2)-max(ay1, by1), 0)

	// 如果没有重叠，交集面积为 0
	intersectionArea := 0
	if overlapWidth > 0 && overlapHeight > 0 {
		intersectionArea = overlapWidth * overlapHeight
	}

	// 总面积减去交集面积得到不重叠部分的面积
	return widthA*heightA + widthB*heightB - intersectionArea
}

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}
