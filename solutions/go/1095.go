// 1095. Find in Mountain Array
package sol

// MountainArray 的 API 接口（题面提供，这里给出最小自洽定义以便单文件编译）。
type MountainArray struct{}

func (m *MountainArray) Get(index int) int   { return 0 }
func (m *MountainArray) Length() int         { return 0 }

// 先二分找到峰值 pivot，再在左侧升序段、右侧降序段分别二分查找 target。
func findInMountainArray(target int, mountainArr *MountainArray) int {
	length := mountainArr.Length()

	// 找峰值
	l, r, pivot := 0, length-1, 0
	for l <= r {
		mid := (l + r) / 2
		md := mountainArr.Get(mid)
		// 中间点的左右值，判断是否为峰值点
		if mid > 0 && mountainArr.Get(mid-1) < md && md > mountainArr.Get(mid+1) {
			pivot = mid
			break
		} else if md < mountainArr.Get(mid+1) { // 右侧递增
			l = mid + 1
		} else { // 左侧递减
			r = mid - 1
		}
	}

	// 在左侧升序部分查找目标值
	l, r = 0, pivot
	for l <= r {
		mid := (l + r) / 2
		md := mountainArr.Get(mid)
		if md == target { // 找到目标值，返回索引
			return mid
		} else if md < target { // 目标在右侧
			l = mid + 1
		} else { // 目标在左侧
			r = mid - 1
		}
	}

	// 在右侧递减部分查找目标值
	l, r = pivot, length-1
	for l <= r {
		mid := (l + r) / 2
		md := mountainArr.Get(mid)
		if md == target { // 找到目标值，返回索引
			return mid
		} else if md > target { // 目标在左侧
			r = mid - 1
		} else { // 目标在右侧
			l = mid + 1
		}
	}

	return -1 // 没找到目标值
}
