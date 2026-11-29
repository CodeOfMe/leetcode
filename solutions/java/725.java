// 725. Split Linked List in Parts
import java.util.*;

class ListNode {
    int val;
    ListNode next;
    ListNode(int x) { val = x; }
}

class Solution {
    public ListNode[] splitListToParts(ListNode root, int k) {
        // 计算链表节点总数并确定每部分的长度和剩余节点数。
        int n = 0;
        ListNode node = root;
        // 计算链表总长度
        while (node != null) {
            n += 1;
            node = node.next;
        }

        int count = n / k;   // 每部分的基本长度
        int residual = n % k; // 剩余节点数，用于分配到前几部分

        int i = 0;
        ListNode[] ret = new ListNode[k]; // 初始化结果数组，大小为k
        ListNode prev = root;
        while (prev != null && k > 0) {
            node = prev;      // 当前部分的起始节点
            int leftover = count; // 每个部分的基本长度计数器

            ret[i] = node;    // 将当前部分的头节点添加到结果中
            i += 1;

            while (node != null && leftover > 1) { // 遍历当前部分，直到达到基本长度减一
                node = node.next;
                leftover -= 1;
            }

            if (node != null && count != 0 && residual > 0) {
                // 如果还有剩余节点且当前部分还未满，则继续分配一个节点
                node = node.next;
                residual -= 1;
            }

            prev = (node != null) ? node.next : null; // 更新prev指针，指向下一个部分的起始位置或null
            if (node != null) { // 断开当前部分与后续链表的连接
                node.next = null;
            }

            k -= 1; // 减少剩余的部分数量
        }

        return ret; // 返回分割后的链表头节点数组
    }
}
