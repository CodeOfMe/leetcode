// 17. Letter Combinations of a Phone Number
import java.util.*;
class Solution {
    public List<String> letterCombinations(String digits) {
        Map<Character, String> dic = new HashMap<>();
        dic.put('2', "abc"); dic.put('3', "def"); dic.put('4', "ghi"); dic.put('5', "jkl");
        dic.put('6', "mno"); dic.put('7', "pqrs"); dic.put('8', "tuv"); dic.put('9', "wxyz");
        List<String> res = new ArrayList<>();
        res.add("");
        for (char dig : digits.toCharArray()) {
            List<String> tmp = new ArrayList<>();
            for (String y : res)
                for (char x : dic.get(dig).toCharArray())
                    tmp.add(y + x);
            res = tmp;
        }
        if (digits.isEmpty()) return new ArrayList<>(); // 空输入返回空（等价 any(res)）
        return res;
    }
}
