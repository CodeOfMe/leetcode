// 914. X of a Kind in a Deck of Cards
import java.util.*;
class Solution {
    public boolean hasGroupsSizeX(int[] deck) {
        // 统计每张牌的数量，再对所有数量求最大公约数，只要 GCD >= 2 就能分组
        Map<Integer, Integer> cnt = new HashMap<>();
        for (int v : deck) cnt.merge(v, 1, Integer::sum);
        int g = 0;
        for (int c : cnt.values()) g = gcd(g, c);
        return g != 1;
    }

    private int gcd(int a, int b) {
        while (b != 0) { int t = a % b; a = b; b = t; }
        return a;
    }
}
