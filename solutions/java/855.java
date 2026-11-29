// 855. Exam Room
import java.util.*;

// 用有序 List 维护已占座位（保持升序），seat 时线性扫描找最大间隔位置
class ExamRoom {
    List<Integer> seated;
    int n;

    public ExamRoom(int n) {
        this.seated = new ArrayList<>();
        this.n = n - 1;
    }

    public int seat() {
        if (seated.isEmpty()) {
            seated.add(0);
            return 0;
        }
        int mx = 0, ind = 0;
        // 遍历相邻已占座位，找中间空位的最大距离
        for (int i = 1; i < seated.size(); i++) {
            int l = seated.get(i - 1), r = seated.get(i);
            if ((r - l) / 2 > mx) {
                mx = (r - l) / 2;
                ind = l + mx;
            }
        }
        // 检查右端空位
        if (seated.get(seated.size() - 1) != n && n - seated.get(seated.size() - 1) > mx) {
            mx = n - seated.get(seated.size() - 1);
            ind = n;
        }
        // 检查左端空位
        if (seated.get(0) >= mx) {
            mx = seated.get(0);
            ind = 0;
        }
        // 插入并保持升序（等价于 Python 的 append + sort）
        seated.add(ind);
        Collections.sort(seated);
        return ind;
    }

    public void leave(int p) {
        seated.remove(Integer.valueOf(p));
    }
}
