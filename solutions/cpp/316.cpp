// 316. Remove Duplicate Letters
#include "common.h"

class Solution {
public:
    // Greedy + monotonic stack: pop the stack top when it is larger than the current character
    // and still appears later on, to guarantee the smallest lexicographic result without duplicates.
    string removeDuplicateLetters(string s) {
        int n = (int)s.size();

        // Record the last occurrence index of each character
        vector<int> rindex(26, -1);
        for (int i = 0; i < n; i++) rindex[s[i] - 'a'] = i;

        string result;                  // Equivalent to the result string, used as a stack
        vector<bool> inResult(26, false);

        // Traverse every character of the string
        for (int i = 0; i < n; i++) {
            char c = s[i];
            // If the current character is already in the result, skip it directly
            if (!inResult[c - 'a']) {
                // If the stack top character is larger than the current one and reappears later, pop it to make room
                while (!result.empty() && c < result.back() && i < rindex[result.back() - 'a']) {
                    inResult[result.back() - 'a'] = false;
                    result.pop_back();
                }
                // Add the qualified character to the result
                result += c;
                inResult[c - 'a'] = true;
            }
        }
        return result;   // Return the final result
    }
};
