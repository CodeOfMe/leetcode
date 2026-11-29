// 564. Find the Closest Palindrome
import java.util.*;
class Solution {
    // 构造 start + reverse(start[:-1] 或 start) 形式的回文候选
    private String buildPal(long start, int K) {
        String startStr = Long.toString(start);
        StringBuilder out = new StringBuilder(startStr);
        // 奇数长度去掉末位再镜像，偶数长度直接镜像整个前缀
        int mirrorFrom = (K % 2 == 1) ? startStr.length() - 1 : startStr.length();
        for (int i = mirrorFrom - 1; i >= 0; i--) out.append(startStr.charAt(i));
        return out.toString();
    }

    private long pow10(int k) {
        long r = 1;
        for (int i = 0; i < k; i++) r *= 10;
        return r;
    }

    // 生成候选回文数：长度相同（由前缀 +/-1 构造）与长度 +/-1（10^k +/-1），
    // 取与原数差最小者；差相同取更小的候选
    public String nearestPalindromic(String S) {
        int K = S.length();
        long orig = Long.parseLong(S);
        List<String> candidates = new ArrayList<>();
        // 基本候选：10^(K-1) 与 10^K 各 +/-1
        for (int k : new int[]{K - 1, K}) {
            long p = pow10(k);
            candidates.add(Long.toString(p - 1));
            candidates.add(Long.toString(p + 1));
        }
        // 前缀候选：前 (K+1)/2 位构成的整数 P，取 P-1, P, P+1 构造回文
        long P = Long.parseLong(S.substring(0, (K + 1) / 2));
        for (long start : new long[]{P - 1, P, P + 1}) candidates.add(buildPal(start, K));

        String ans = null;
        long ansVal = 0, ansDelta = 0;
        for (String cand : candidates) {
            if (cand.equals(S)) continue;                 // 排除与原数相同
            if (cand.length() >= 2 && cand.startsWith("00")) continue; // 排除非法前导零
            long val = Long.parseLong(cand);
            long delta = Math.abs(orig - val);
            if (ans == null || delta < ansDelta || (delta == ansDelta && val < ansVal)) {
                ans = cand;
                ansVal = val;
                ansDelta = delta;
            }
        }
        return ans;
    }
}
