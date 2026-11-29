// 28. Implement strStr()
import java.util.*;
class Solution {
    // 用 indexOf 查找 needle 在 haystack 中的起始索引，找不到返回 -1
    public int strStr(String haystack, String needle) {
        return haystack.indexOf(needle);
    }
}
