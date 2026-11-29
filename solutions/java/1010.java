// 1010. Pairs of Songs With Total Durations Divisible by 60
class Solution {
    // 计数配对：mod[k] 记录余数 k 的出现次数，mod[60] 复用为答案（对应 Python mod[-1]）
    public int numPairsDivisibleBy60(int[] time) {
        int[] mod = new int[61];
        for (int t : time) {
            int r = t % 60;
            int need = (60 - r) % 60;
            mod[60] += mod[need];
            mod[r] += 1;
        }
        return mod[60];
    }
}
