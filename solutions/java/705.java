// 705. Design HashSet
import java.util.*;
class MyHashSet {
    // 大小为 1000001 的布尔数组，初值均为 false
    private boolean[] arr;

    public MyHashSet() {
        arr = new boolean[1000001];
    }

    // 添加一个键
    public void add(int key) { arr[key] = true; }

    // 移除一个键
    public void remove(int key) { arr[key] = false; }

    // 判断是否包含某个键
    public boolean contains(int key) { return arr[key]; }
}
