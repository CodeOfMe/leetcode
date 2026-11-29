// 736. Parse Lisp Expression
import java.util.*;
class Solution {
    public int evaluate(String expression) {
        // 初始化作用域和表达式项列表，根节点默认为 "root"
        List<Map<String, String>> scopes = new ArrayList<>();
        scopes.add(new HashMap<>());
        List<List<String>> items = new ArrayList<>();
        List<String> root = new ArrayList<>();
        root.add("root");
        items.add(root);

        String[] tokens = expression.replace(")", " )").split("\\s+");
        for (String tk : tokens) {
            String item = tk;
            if (item.charAt(0) == '(') {
                // 遇到新的表达式块，添加新项并判断当前操作类型
                List<String> nl = new ArrayList<>();
                nl.add(item.substring(1));
                items.add(nl);
                if (item.substring(1).equals("let")) {
                    scopes.add(new HashMap<>(scopes.get(scopes.size() - 1)));
                }
                continue;
            } else if (item.equals(")")) {
                // 结束一个表达式块，根据块的类型进行计算或返回结果，并更新作用域和项列表
                List<String> top = items.get(items.size() - 1);
                if (top.get(0).equals("add")) {
                    item = String.valueOf(Integer.parseInt(top.get(1)) + Integer.parseInt(top.get(top.size() - 1)));
                } else if (top.get(0).equals("mult")) {
                    item = String.valueOf(Integer.parseInt(top.get(1)) * Integer.parseInt(top.get(top.size() - 1)));
                } else {
                    item = top.get(top.size() - 1);
                    if (scopes.get(scopes.size() - 1).containsKey(item)) {
                        item = scopes.get(scopes.size() - 1).get(item);
                    }
                    scopes.remove(scopes.size() - 1);
                }
                items.remove(items.size() - 1);
            }

            Map<String, String> curScope = scopes.get(scopes.size() - 1);
            List<String> curItems = items.get(items.size() - 1);
            // 判断当前项是否已在作用域中，并根据情况进行值替换
            if (curScope.containsKey(item)
                    && (!curItems.get(0).equals("let") || curItems.size() % 2 == 0)) {
                item = curScope.get(item);
            }

            // 处理 "let" 表达式，记录变量名和对应值
            curScope = scopes.get(scopes.size() - 1);
            curItems = items.get(items.size() - 1);
            if (curItems.get(0).equals("let") && isInt(item)) {
                curScope.put(curItems.get(curItems.size() - 1), item);
            }

            // 将当前项添加到当前操作的末尾
            curItems.add(item);
        }

        // 返回最终结果
        List<String> last = items.get(items.size() - 1);
        return Integer.parseInt(last.get(last.size() - 1));
    }

    // 对应 Python 的 item.lstrip("-").isdigit()
    private boolean isInt(String s) {
        String t = s.startsWith("-") ? s.substring(1) : s;
        if (t.isEmpty()) return false;
        for (char c : t.toCharArray()) {
            if (!Character.isDigit(c)) return false;
        }
        return true;
    }
}
