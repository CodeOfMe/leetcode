// 705. Design HashSet
package sol

type MyHashSet struct {
	arr []bool
}

// Constructor 初始化大小为 1000001 的布尔数组，初值均为 false
func Constructor() MyHashSet {
	return MyHashSet{arr: make([]bool, 1000001)}
}

// Add 添加一个键
func (m *MyHashSet) Add(key int) { m.arr[key] = true }

// Remove 移除一个键
func (m *MyHashSet) Remove(key int) { m.arr[key] = false }

// Contains 判断是否包含某个键
func (m *MyHashSet) Contains(key int) bool { return m.arr[key] }
