// 832. Flipping an Image
impl Solution {
    pub fn flip_and_invert_image(image: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        // 每行先水平翻转再逐位取反（1-x）
        image
            .into_iter()
            .map(|row| {
                row.into_iter()
                    .rev()
                    .map(|x| 1 - x)
                    .collect()
            })
            .collect()
    }
}
