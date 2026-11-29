// 316. Remove Duplicate Letters
#include "common.h"

// Greedy + monotonic stack: pop the stack top when it is larger than the current character
// and still appears later on, to guarantee the smallest lexicographic result without duplicates.
char* removeDuplicateLetters(char* s) {
    int n = (int)strlen(s);

    // Record the last occurrence index of each character
    int rindex[26];
    for (int i = 0; i < 26; i++) rindex[i] = -1;
    for (int i = 0; i < n; i++) rindex[s[i] - 'a'] = i;

    char* result = (char*)malloc(sizeof(char) * (n + 1));  // Equivalent to the result string, used as a stack
    int top = 0;
    bool inResult[26];
    for (int i = 0; i < 26; i++) inResult[i] = false;

    // Traverse every character of the string
    for (int i = 0; i < n; i++) {
        char c = s[i];
        // If the current character is already in the result, skip it directly
        if (!inResult[c - 'a']) {
            // If the stack top character is larger than the current one and reappears later, pop it to make room
            while (top > 0 && c < result[top - 1] && i < rindex[result[top - 1] - 'a']) {
                inResult[result[top - 1] - 'a'] = false;
                top--;
            }
            // Add the qualified character to the result
            result[top++] = c;
            inResult[c - 'a'] = true;
        }
    }
    result[top] = '\0';
    return result;   // Return the final result
}
