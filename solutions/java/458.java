// 458. Poor Pigs
class Solution {
    // 每只猪有 (minutesToTest / minutesToDie + 1) 种状态，
    // pigs 只猪能编码 states^pigs 个桶，找到最小的 pigs 使其 >= buckets。
    public int poorPigs(int buckets, int minutesToDie, int minutesToTest) {
        int states = minutesToTest / minutesToDie + 1;
        int pigs = 0;
        long cover = 1; // states^pigs
        while (cover < buckets) {
            cover *= states;
            pigs++;
        }
        return pigs;
    }
}
