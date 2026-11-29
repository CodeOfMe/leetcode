// 706. Design HashMap
struct MyHashMap {
    // 大小为 1000001 的数组，初值均为 -1
    arr: Vec<i32>,
}

impl MyHashMap {
    fn new() -> Self {
        MyHashMap { arr: vec![-1i32; 1000001] }
    }

    // 插入或更新键值对
    fn put(&mut self, key: i32, value: i32) {
        self.arr[key as usize] = value;
    }

    // 按键获取值，不存在返回 -1
    fn get(&self, key: i32) -> i32 {
        self.arr[key as usize]
    }

    // 移除键及其值
    fn remove(&mut self, key: i32) {
        self.arr[key as usize] = -1;
    }
}
