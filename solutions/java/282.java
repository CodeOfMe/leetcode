// 282. Expression Add Operators
import java.util.*;
class Solution {
    // 每个表达式串 s 唯一确定 (val,cur,coeff)，从同一前缀扩展的子串互不相同，
    // 用 HashSet 封装 state 忠实还原 Python 的状态集合去重。逐字符 BFS，最终取 val==target。
    static final class State {
        final String s; final long val, cur, coeff;
        State(String s, long val, long cur, long coeff) {
            this.s = s; this.val = val; this.cur = cur; this.coeff = coeff;
        }
        public boolean equals(Object o) {
            if (!(o instanceof State)) return false;
            State t = (State) o;
            return val == t.val && cur == t.cur && coeff == t.coeff && s.equals(t.s);
        }
        public int hashCode() {
            int h = s.hashCode();
            h = 31 * h + Long.hashCode(val);
            h = 31 * h + Long.hashCode(cur);
            h = 31 * h + Long.hashCode(coeff);
            return h;
        }
    }

    public List<String> addOperators(String num, int target) {
        HashSet<State> q = new HashSet<>();
        q.add(new State("", 0, 0, 1));
        for (int i = 0; i < num.length(); i++) {
            long c = num.charAt(i) - '0';
            char ch = num.charAt(i);
            HashSet<State> nq = new HashSet<>();
            for (State st : q) {
                String s = st.s;
                long val = st.val, cur = st.cur, coeff = st.coeff;
                if (i > 0) {
                    nq.add(new State(s + "+" + ch, val + c, c, 1));
                    nq.add(new State(s + "-" + ch, val - c, c, -1));
                    nq.add(new State(s + "*" + ch, val + cur * coeff * (c - 1), c, cur * coeff));
                }
                // 处理前导零
                if (!s.isEmpty() && s.charAt(s.length() - 1) == '0' && cur == 0) continue;
                long pre = cur;
                long nc = cur * 10 + c;
                nq.add(new State(s + ch, val + coeff * (nc - pre), nc, coeff));
            }
            q = nq;
        }
        List<String> res = new ArrayList<>();
        for (State st : q) if (st.val == (long) target) res.add(st.s);
        return res;
    }
}
