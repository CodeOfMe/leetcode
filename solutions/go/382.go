// 382. Linked List Random Node
package sol

import "math/rand"

type ListNode struct {
    Val  int
    Next *ListNode
}

// 初始化时将链表转换为数组 arr
type Solution struct {
    arr []int
}

func LRConstructor(head *ListNode) Solution {
    var arr []int
    for cur := head; cur != nil; cur = cur.Next { // 遍历链表
        arr = append(arr, cur.Val)
    }
    return Solution{arr: arr}
}

func (this *Solution) GetRandom() int { // 随机返回 arr 中的一个元素
    return this.arr[rand.Intn(len(this.arr))]
}
