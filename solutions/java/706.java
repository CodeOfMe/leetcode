// 706. Design HashMap
import java.util.*;
class MyHashMap {
    // 大小为 1000001 的数组，初值均为 -1
    private int[] arr;

    public MyHashMap() {
        arr = new int[1000001];
        Arrays.fill(arr, -1);
    }

    // 插入或更新键值对
    public void put(int key, int value) { arr[key] = value; }

    // 按键获取值，不存在返回 -1
    public int get(int key) { return arr[key]; }

    // 移除键及其值
    public void remove(int key) { arr[key] = -1; }
}
