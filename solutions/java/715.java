// 715. Range Module
import java.util.*;
class RangeModule {
    // 存储成对的边界标记点
    private List<Integer> X = new ArrayList<>();

    static int bl(List<Integer> x, int v) {
        int i = Collections.binarySearch(x, v);
        return i >= 0 ? i : -(i + 1);
    }
    static int br(List<Integer> x, int v) {
        int i = Collections.binarySearch(x, v);
        int p = i >= 0 ? i : -(i + 1);
        while (p < x.size() && x.get(p) <= v) p++;
        return p;
    }

    void splice(int i, int j, List<Integer> add) {
        List<Integer> tmp = new ArrayList<>();
        for (int k = 0; k < i; k++) tmp.add(X.get(k));
        tmp.addAll(add);
        for (int k = j; k < X.size(); k++) tmp.add(X.get(k));
        X = tmp;
    }

    public RangeModule() {}

    // 添加范围 [left, right)
    public void addRange(int left, int right) {
        int i = bl(X, left), j = br(X, right);
        List<Integer> add = new ArrayList<>();
        if (i % 2 == 0) add.add(left);
        if (j % 2 == 0) add.add(right);
        splice(i, j, add);
    }

    // 查询 [left, right) 是否全部被覆盖
    public boolean queryRange(int left, int right) {
        int i = br(X, left), j = bl(X, right);
        return i == j && i % 2 == 1;
    }

    // 移除范围 [left, right)
    public void removeRange(int left, int right) {
        int i = bl(X, left), j = br(X, right);
        List<Integer> add = new ArrayList<>();
        if (i % 2 == 1) add.add(left);
        if (j % 2 == 1) add.add(right);
        splice(i, j, add);
    }
}
