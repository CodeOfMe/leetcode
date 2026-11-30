// 307. Range Sum Query - Mutable
import java.util.*;

class NumArray {
    // 与 Python 一致：数组下标表示的线段树，dfs 递归 build/update/query。
    private long[] tree;
    private int n;

    private static int pow2ceil(int x) {
        int p = 1;
        while (p < x) p <<= 1;
        return p;
    }

    public NumArray(int[] nums) {
        n = nums.length;
        if (n > 0) {
            tree = new long[2 * pow2ceil(n) - 1];
            build(nums, 0, 0, n - 1);
        }
    }

    private void build(int[] nums, int node, int s, int e) {
        if (s == e) { tree[node] = nums[s]; return; }
        int m = (s + e) / 2;
        build(nums, 2 * node + 1, s, m);
        build(nums, 2 * node + 2, m + 1, e);
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    private void upd(int node, int s, int e, int idx, int val) {
        if (s == e) { tree[node] = val; return; }
        int m = (s + e) / 2;
        if (s <= idx && idx <= m) upd(2 * node + 1, s, m, idx, val);
        else upd(2 * node + 2, m + 1, e, idx, val);
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    public void update(int i, int val) { upd(0, 0, n - 1, i, val); }

    private long qry(int node, int s, int e, int l, int r) {
        if (r < s || l > e) return 0;
        if (l <= s && e <= r) return tree[node];
        int m = (s + e) / 2;
        return qry(2 * node + 1, s, m, l, r) + qry(2 * node + 2, m + 1, e, l, r);
    }

    public int sumRange(int i, int j) { return (int) qry(0, 0, n - 1, i, j); }
}
