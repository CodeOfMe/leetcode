// 316. Remove Duplicate Letters
impl Solution {
    // Greedy + monotonic stack: pop the stack top when it is larger than the current character
    // and still appears later on, to guarantee the smallest lexicographic result without duplicates.
    pub fn remove_duplicate_letters(s: String) -> String {
        let bytes = s.as_bytes();
        // Record the last occurrence index of each character
        let mut rindex = vec![-1i32; 26];
        for (i, &b) in bytes.iter().enumerate() {
            rindex[(b - b'a') as usize] = i as i32;
        }

        // Equivalent to the result string (used as a stack) plus the in-stack membership set
        let mut result: Vec<u8> = Vec::new();
        let mut in_result = vec![false; 26];

        // Traverse every character of the string
        for (i, &c) in bytes.iter().enumerate() {
            // If the current character is already in the result, skip it directly
            if !in_result[(c - b'a') as usize] {
                // If the stack top character is larger than the current one and reappears later, pop it to make room
                while let Some(&top) = result.last() {
                    if (c as i32) < top as i32 && (i as i32) < rindex[(top - b'a') as usize] {
                        in_result[(top - b'a') as usize] = false;
                        result.pop();
                    } else {
                        break;
                    }
                }
                // Add the qualified character to the result
                result.push(c);
                in_result[(c - b'a') as usize] = true;
            }
        }
        // Return the final result
        String::from_utf8(result).unwrap()
    }
}
