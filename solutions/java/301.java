// 301. Remove Invalid Parentheses
import java.util.*;
class Solution {
    static class State {
        String st; int l, r, lCur, rCur;
        State(String st, int l, int r, int lCur, int rCur) {
            this.st = st; this.l = l; this.r = r; this.lCur = lCur; this.rCur = rCur;
        }
    }
    public List<String> removeInvalidParentheses(String s) {
        // 与 Python 一致：用集合逐字符扩展并去重状态；同层中计数由结果串唯一决定，
        // 故按字符串去重等价于按元组去重。
        int l = 0, r = 0;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c != '(' && c != ')') continue;
            if (c == '(') l++;
            else if (l > 0) l--;
            else r++;
        }
        ArrayList<State> q = new ArrayList<>();
        q.add(new State("", l, r, 0, 0));
        for (int idx = 0; idx < s.length(); idx++) {
            char c = s.charAt(idx);
            HashSet<String> seen = new HashSet<>();
            ArrayList<State> nxt = new ArrayList<>();
            for (State cur : q) {
                if (c == '(') {
                    add(seen, nxt, cur.st + c, cur.l, cur.r, cur.lCur + 1, cur.rCur);
                    if (cur.l > 0) add(seen, nxt, cur.st, cur.l - 1, cur.r, cur.lCur, cur.rCur);
                } else if (c == ')') {
                    if (cur.lCur > 0) add(seen, nxt, cur.st + c, cur.l, cur.r, cur.lCur - 1, cur.rCur);
                    else add(seen, nxt, cur.st + c, cur.l, cur.r, cur.lCur, cur.rCur + 1);
                    if (cur.r > 0) add(seen, nxt, cur.st, cur.l, cur.r - 1, cur.lCur, cur.rCur);
                } else {
                    add(seen, nxt, cur.st + c, cur.l, cur.r, cur.lCur, cur.rCur);
                }
            }
            q = nxt;
        }
        LinkedHashSet<String> ans = new LinkedHashSet<>();
        for (State st : q)
            if (st.l == 0 && st.r == 0 && st.lCur == 0 && st.rCur == 0) ans.add(st.st);
        return new ArrayList<>(ans);
    }
    private void add(HashSet<String> seen, ArrayList<State> nxt, String st, int l, int r, int lCur, int rCur) {
        if (seen.add(st)) nxt.add(new State(st, l, r, lCur, rCur));
    }
}
