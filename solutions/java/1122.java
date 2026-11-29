// 1122. Relative Sort Array
import java.util.*;
class Solution {
    public int[] relativeSortArray(int[] arr1, int[] arr2) {
        // arr2 中元素的下标作为第一排序键，不在 arr2 中的用 len(arr2)+x 排到末尾且升序
        Map<Integer, Integer> rank = new HashMap<>();
        for (int i = 0; i < arr2.length; i++) rank.put(arr2[i], i);
        Integer[] a = new Integer[arr1.length];
        for (int i = 0; i < arr1.length; i++) a[i] = arr1[i];
        Arrays.sort(a, (x, y) -> {
            int kx = rank.containsKey(x) ? rank.get(x) : arr2.length + x;
            int ky = rank.containsKey(y) ? rank.get(y) : arr2.length + y;
            return Integer.compare(kx, ky);
        });
        int[] res = new int[arr1.length];
        for (int i = 0; i < a.length; i++) res[i] = a[i];
        return res;
    }
}
