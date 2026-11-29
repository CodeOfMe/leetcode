// 17. Letter Combinations of a Phone Number
package sol

// 逐位做笛卡尔积：res 初始为 [""]，每读一个数字把当前结果与各字母拼接
func letterCombinations(digits string) []string {
    dic := map[byte]string{
        '2': "abc", '3': "def", '4': "ghi", '5': "jkl",
        '6': "mno", '7': "pqrs", '8': "tuv", '9': "wxyz",
    }
    res := []string{""}
    for i := 0; i < len(digits); i++ {
        tmp := []string{}
        letters := dic[digits[i]]
        for _, y := range res {
            for j := 0; j < len(letters); j++ {
                tmp = append(tmp, y+string(letters[j]))
            }
        }
        res = tmp
    }
    if len(digits) == 0 {
        return []string{} // 空输入返回空（等价 any(res)）
    }
    return res
}
