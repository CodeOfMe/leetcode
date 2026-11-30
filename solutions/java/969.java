// 969. Pancake Sorting
import java.util.*;
class Solution {
    public List<Integer> pancakeSort(int[] A) {
        List<Integer> res = new ArrayList<>();
        List<Integer> list = new ArrayList<>();
        for (int v : A) list.add(v);
        int n = list.size();
        for (int x = n; x > 1; x--) {
            int i = list.indexOf(x);
            res.add(i + 1);
            res.add(x);
            List<Integer> tmp = new ArrayList<>();
            for (int k = n - 1; k > i; k--) tmp.add(list.get(k)); // A[:i:-1]
            for (int k = 0; k < i; k++) tmp.add(list.get(k));     // A[:i]
            list = tmp;
            n = list.size();
        }
        return res;
    }
}
