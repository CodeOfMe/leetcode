// 770. Basic Calculator IV
import java.util.*;
class Solution {
    // 项 Term: 变量名列表(升序) + 系数。多项式是有序项序列(长度降序、同长字典序升序)。
    static class Term {
        List<String> v; int c;
        Term(List<String> v, int c) { this.v = v; this.c = c; }
    }
    Map<String, Integer> d = new HashMap<>();
    List<String> ts = new ArrayList<>();
    int idx = 0;

    static boolean before(List<String> a, List<String> b) {
        if (a.size() > b.size()) return true;
        if (a.size() < b.size()) return false;
        String sa = String.join("\u0000", a), sb = String.join("\u0000", b);
        return sa.compareTo(sb) < 0;
    }
    static boolean same(List<String> a, List<String> b) {
        if (a.size() != b.size()) return false;
        for (int k = 0; k < a.size(); k++) if (!a.get(k).equals(b.get(k))) return false;
        return true;
    }
    List<Term> add(List<Term> p, List<Term> q) {
        List<Term> r = new ArrayList<>();
        int i = 0, j = 0;
        while (i < p.size() && j < q.size()) {
            if (same(p.get(i).v, q.get(j).v)) {
                if (p.get(i).c + q.get(j).c != 0)
                    r.add(new Term(p.get(i).v, p.get(i).c + q.get(j).c));
                i++; j++;
            } else if (before(p.get(i).v, q.get(j).v)) { r.add(p.get(i)); i++; }
            else { r.add(q.get(j)); j++; }
        }
        while (i < p.size()) { r.add(p.get(i)); i++; }
        while (j < q.size()) { r.add(q.get(j)); j++; }
        return r;
    }
    List<Term> neg(List<Term> p) {
        List<Term> r = new ArrayList<>();
        for (Term t : p) r.add(new Term(t.v, -t.c));
        return r;
    }
    List<Term> sub(List<Term> p, List<Term> q) { return add(p, neg(q)); }
    List<Term> mult(List<Term> p, List<Term> q) {
        List<Term> r = new ArrayList<>();
        for (Term t : p)
            for (Term u : q) {
                List<String> v = new ArrayList<>(t.v);
                v.addAll(u.v);
                Collections.sort(v);
                List<Term> one = new ArrayList<>();
                one.add(new Term(v, t.c * u.c));
                r = add(r, one);
            }
        return r;
    }
    int prec(String c) {
        if (c.equals(")")) return 0;
        if (c.equals("+") || c.equals("-")) return 1;
        return 2;
    }
    List<Term> expr(int p) {
        List<Term> v = new ArrayList<>();
        String t0 = ts.get(idx);
        if (t0.equals("(")) { idx++; v = expr(0); idx++; }
        else if (t0.equals("-")) { idx++; v = neg(expr(3)); }
        else if (Character.isDigit(t0.charAt(0))) {
            int val = Integer.parseInt(t0);
            if (val != 0) v.add(new Term(new ArrayList<>(), val));
        } else {
            Integer val = d.get(t0);
            if (val != null) { if (val != 0) v.add(new Term(new ArrayList<>(), val)); }
            else {
                List<String> one = new ArrayList<>(); one.add(t0);
                v.add(new Term(one, 1));
            }
        }
        while (idx < ts.size() - 2 && prec(ts.get(idx + 1)) > p) {
            String op = ts.get(idx + 1);
            idx += 2;
            List<Term> v2 = expr(prec(op));
            if (op.equals("+")) v = add(v, v2);
            else if (op.equals("-")) v = sub(v, v2);
            else if (op.equals("*")) v = mult(v, v2);
        }
        return v;
    }

    public List<String> basicCalculatorIV(String s, List<String> evalvars, List<Integer> evalints) {
        s = s.replace(" ", "");
        for (int i = 0; i < evalvars.size(); i++) d.put(evalvars.get(i), evalints.get(i));
        // 模拟 re.findall(r'\d+|[-()+*]|[^-()+*]+')
        for (int i = 0; i < s.length(); ) {
            char c = s.charAt(i);
            if (Character.isDigit(c)) {
                int a = i; while (i < s.length() && Character.isDigit(s.charAt(i))) i++;
                ts.add(s.substring(a, i));
            } else if (c == '-' || c == '(' || c == ')' || c == '+' || c == '*') {
                ts.add(String.valueOf(c)); i++;
            } else {
                int a = i;
                while (i < s.length() && !Character.isDigit(s.charAt(i)) &&
                       s.charAt(i) != '-' && s.charAt(i) != '(' && s.charAt(i) != ')' &&
                       s.charAt(i) != '+' && s.charAt(i) != '*') i++;
                ts.add(s.substring(a, i));
            }
        }
        idx = 0;
        List<Term> res = expr(3);
        StringBuilder full = new StringBuilder();
        for (Term t : res) {
            List<String> rev = new ArrayList<>();
            for (int k = t.v.size() - 1; k >= 0; k--) rev.add(t.v.get(k));
            String name = String.join("*", rev);
            full.append(t.c).append(" * ").append(name);
        }
        String trimmed = full.toString().replaceAll("^[+ ]+|[+ ]+$", "");
        List<String> ans = new ArrayList<>();
        ans.add(trimmed);
        return ans;
    }
}
