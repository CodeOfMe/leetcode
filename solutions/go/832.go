// 832. Flipping an Image
package sol

func flipAndInvertImage(image [][]int) [][]int {
    // 每行先水平翻转再逐位取反（1-x）
    for _, row := range image {
        n := len(row)
        for i := 0; i < n/2; i++ {
            row[i], row[n-1-i] = row[n-1-i], row[i]
        }
        for i := range row {
            row[i] = 1 - row[i]
        }
    }
    return image
}
