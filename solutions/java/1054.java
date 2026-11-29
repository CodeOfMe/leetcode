// 1054. Distant Barcodes
import java.util.*;

class Solution {
    // Counter 频次，按 (频次,值) 升序展开 ref；偶数位从尾部（高频）取，再奇数位。
    public int[] rearrangeBarcodes(int[] barcodes) {
        Map<Integer, Integer> freq = new HashMap<>();
        for (int b : barcodes) freq.merge(b, 1, Integer::sum);
        List<int[]> items = new ArrayList<>(); // [频次, 值]
        for (Map.Entry<Integer, Integer> e : freq.entrySet())
            items.add(new int[]{e.getValue(), e.getKey()});
        items.sort((a, b) -> a[0] != b[0] ? a[0] - b[0] : a[1] - b[1]);

        List<Integer> ref = new ArrayList<>();
        for (int[] it : items)
            for (int t = 0; t < it[0]; t++) ref.add(it[1]);

        int pos = ref.size() - 1;
        for (int i = 0; i < barcodes.length; i += 2) barcodes[i] = ref.get(pos--);
        for (int i = 1; i < barcodes.length; i += 2) barcodes[i] = ref.get(pos--);
        return barcodes;
    }
}
