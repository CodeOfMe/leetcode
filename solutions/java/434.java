// 434. Number of Segments in a String
class Solution {
    // 统计由空格分隔的单词个数，等价于 Python 的 len(s.split())
    public int countSegments(String s) {
        int res = 0;
        boolean inWord = false;
        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == ' ') {
                inWord = false;
            } else if (!inWord) {
                inWord = true;
                res++;
            }
        }
        return res;
    }
}
