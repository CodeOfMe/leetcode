// 706. Design HashMap
package sol

type MyHashMap struct {
	arr []int
}

// Constructor 初始化大小为 1000001 的数组，初值均为 -1
func Constructor() MyHashMap {
	arr := make([]int, 1000001)
	for i := range arr {
		arr[i] = -1
	}
	return MyHashMap{arr: arr}
}

// Put 插入或更新键值对
func (m *MyHashMap) Put(key int, value int) { m.arr[key] = value }

// Get 按键获取值，不存在返回 -1
func (m *MyHashMap) Get(key int) int { return m.arr[key] }

// Remove 移除键及其值
func (m *MyHashMap) Remove(key int) { m.arr[key] = -1 }
