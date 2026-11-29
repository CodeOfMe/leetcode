// 804. Unique Morse Code Words
import java.util.*;
class Solution {
    public int uniqueMorseRepresentations(String[] words) {
        Set<String> dic = new HashSet<>();
        String[] letters = {".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
                ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
                "..-", "...-", ".--", "-..-", "-.--", "--.."};
        for (String word : words) {
            StringBuilder code = new StringBuilder();
            for (char letter : word.toCharArray()) {
                code.append(letters[letter - 'a']);
            }
            if (!dic.contains(code.toString())) dic.add(code.toString());
        }
        return dic.size();
    }
}
