// 901. Online Stock Span
import java.util.*;
class StockSpanner {
    List<Integer> arr = new ArrayList<>();       // 价格序列
    List<Integer> res = new ArrayList<>();       // 对应跨度

    public StockSpanner() {}

    public int next(int price) {
        int span;
        if (!arr.isEmpty() && arr.get(arr.size() - 1) > price) {
            span = 1;                            // 前一日更贵，跨度为 1
        } else {
            int i = arr.size() - 1;
            while (i >= 0) {
                if (arr.get(i) <= price && res.get(i) != 0) i -= res.get(i);  // 跳过可合并前段
                else break;
            }
            span = arr.size() - i;
        }
        arr.add(price);
        res.add(span);
        return span;
    }
}
