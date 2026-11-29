// 383. Ransom Note
import java.util.*;
class Solution {
    // 统计 magazine 中每个字符的次数，逐个消耗 ransomNote 所需字符
    public boolean canConstruct(String ransomNote, String magazine) {
        int[] cnt = new int[256];
        for (char c : magazine.toCharArray()) cnt[c]++;
        for (char c : ransomNote.toCharArray()) {
            if (cnt[c] > 0) cnt[c]--;
            else return false;
        }
        return true;
    }
}
