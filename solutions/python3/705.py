
class MyHashSet:

    # 构造函数，初始化一个大小为 1000001 的布尔数组，初值均为 False
    def __init__(self):
        self.arr = [False] * 1000001

    # 向集合中添加一个键
    def add(self, key: int) -> None:
        self.arr[key] = True

    # 从集合中移除一个键
    def remove(self, key: int) -> None:
        self.arr[key] = False

    # 判断集合中是否存在某个键
    def contains(self, key: int) -> bool:
        return self.arr[key]
