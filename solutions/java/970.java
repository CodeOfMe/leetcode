// 970. Powerful Integers
import java.util.*;
class Solution {
    public List<Integer> powerfulIntegers(int x, int y, int bound) {
        Set<Integer> res = new TreeSet<>();
        for (long px = 1; px <= bound; px *= x) {
            for (long py = 1; px + py <= bound; py *= y) {
                res.add((int)(px + py));
                if (y == 1) break;
            }
            if (x == 1) break;
        }
        return new ArrayList<>(res);
    }
}
