// 705. Design HashSet
struct MyHashSet {
    // 大小为 1000001 的布尔数组，初值均为 false
    arr: Vec<bool>,
}

impl MyHashSet {
    fn new() -> Self {
        MyHashSet { arr: vec![false; 1000001] }
    }

    // 添加一个键
    fn add(&mut self, key: i32) {
        self.arr[key as usize] = true;
    }

    // 移除一个键
    fn remove(&mut self, key: i32) {
        self.arr[key as usize] = false;
    }

    // 判断是否包含某个键
    fn contains(&self, key: i32) -> bool {
        self.arr[key as usize]
    }
}
