// 316. Remove Duplicate Letters
import java.util.*;
class Solution {
    // Greedy + monotonic stack: pop the stack top when it is larger than the current character
    // and still appears later on, to guarantee the smallest lexicographic result without duplicates.
    public String removeDuplicateLetters(String s) {
        int n = s.length();

        // Record the last occurrence index of each character
        int[] rindex = new int[26];
        Arrays.fill(rindex, -1);
        for (int i = 0; i < n; i++) rindex[s.charAt(i) - 'a'] = i;

        StringBuilder result = new StringBuilder();  // Equivalent to the result string, used as a stack
        boolean[] inResult = new boolean[26];

        // Traverse every character of the string
        for (int i = 0; i < n; i++) {
            char c = s.charAt(i);
            // If the current character is already in the result, skip it directly
            if (!inResult[c - 'a']) {
                // If the stack top character is larger than the current one and reappears later, pop it to make room
                while (result.length() > 0 && c < result.charAt(result.length() - 1)
                        && i < rindex[result.charAt(result.length() - 1) - 'a']) {
                    inResult[result.charAt(result.length() - 1) - 'a'] = false;
                    result.deleteCharAt(result.length() - 1);
                }
                // Add the qualified character to the result
                result.append(c);
                inResult[c - 'a'] = true;
            }
        }
        return result.toString();   // Return the final result
    }
}
