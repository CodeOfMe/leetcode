// 318. Maximum Product of Word Lengths
import java.util.*;
class Solution {
    public int maxProduct(String[] words) {
        int n = words.length;
        int[] masks = new int[n];
        int[] lens = new int[n];
        // Each word is encoded as a 26-bit mask (bit k set if letter 'a'+k appears)
        for (int i = 0; i < n; i++) {
            int mask = 0;
            for (int k = 0; k < words[i].length(); k++)
                mask |= 1 << (words[i].charAt(k) - 'a');
            masks[i] = mask;
            lens[i] = words[i].length();
        }
        // Sort words by length descending
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        Arrays.sort(idx, (a, b) -> lens[b] - lens[a]);
        int[] sm = new int[n], sl = new int[n];
        for (int i = 0; i < n; i++) { sm[i] = masks[idx[i]]; sl[i] = lens[idx[i]]; }

        int mx = 0;
        // Double loop over all possible word pairs
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                int prod = sl[i] * sl[j];
                // If the current product can't beat the best, break the inner loop
                if (prod <= mx) break;
                // If the two words share no common character, update the maximum product
                else if ((sm[i] & sm[j]) == 0) mx = prod;
            }
        }
        return mx;
    }
}
