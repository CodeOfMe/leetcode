// 520. Detect Capital
class Solution {
    // 检查单词的大写使用是否正确：首字母大写且其余全小写，或全大写，或全小写。
    public boolean detectCapitalUse(String word) {
        int n = word.length();
        boolean allUpper = true, allLower = true;
        for (int i = 0; i < n; i++) {
            if (!Character.isUpperCase(word.charAt(i))) allUpper = false;
            if (!Character.isLowerCase(word.charAt(i))) allLower = false;
        }
        // 首字母大写且其余全小写
        boolean firstUpperRestLower = Character.isUpperCase(word.charAt(0));
        for (int i = 1; i < n; i++)
            if (!Character.isLowerCase(word.charAt(i))) { firstUpperRestLower = false; break; }

        return firstUpperRestLower || allUpper || allLower;
    }
}
