// 316. Remove Duplicate Letters
package sol

// Greedy + monotonic stack: pop the stack top when it is larger than the current character
// and still appears later on, to guarantee the smallest lexicographic result without duplicates.
func removeDuplicateLetters(s string) string {
    n := len(s)

    // Record the last occurrence index of each character
    rindex := make([]int, 26)
    for i := range rindex {
        rindex[i] = -1
    }
    for i := 0; i < n; i++ {
        rindex[s[i]-'a'] = i
    }

    // Equivalent to the result string, used as a stack, plus the in-stack membership set
    result := []byte{}
    inResult := make([]bool, 26)

    // Traverse every character of the string
    for i := 0; i < n; i++ {
        c := s[i]
        // If the current character is already in the result, skip it directly
        if !inResult[c-'a'] {
            // If the stack top character is larger than the current one and reappears later, pop it to make room
            for len(result) > 0 && c < result[len(result)-1] && i < rindex[result[len(result)-1]-'a'] {
                inResult[result[len(result)-1]-'a'] = false
                result = result[:len(result)-1]
            }
            // Add the qualified character to the result
            result = append(result, c)
            inResult[c-'a'] = true
        }
    }
    // Return the final result
    return string(result)
}
