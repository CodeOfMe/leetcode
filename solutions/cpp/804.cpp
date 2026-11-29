// 804. Unique Morse Code Words
#include "common.h"
class Solution {
public:
    // 把每个单词转成 Morse 码，用集合去重，返回不同编码数。
    int uniqueMorseRepresentations(vector<string>& words) {
        unordered_set<string> dic;
        vector<string> letters = {
            ".-","-...","-.-.","-..",".","..-.","--.","....","..",".---",
            "-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-",
            "..-","...-",".--","-..-","-.--","--.."
        };
        for (string& word : words) {
            string code;
            for (char letter : word) code += letters[letter - 'a'];
            dic.insert(code);
        }
        return (int)dic.size();
    }
};
