// 331. Verify Preorder Serialization of a Binary Tree
import java.util.*;

class Solution {
    // 判断前序序列化（逗号分隔，'#' 表示空节点）能否构成有效二叉树
    public boolean isValidSerialization(String preorder) {
        List<String> stack = new ArrayList<>();

        for (String tok : preorder.split(",")) {
            // 将当前 token 压入栈中
            stack.add(tok);

            // 当栈顶两个元素都是 '#' 时，凑成一个完整子树，进行归约
            while (stack.size() > 1
                    && stack.get(stack.size() - 1).equals("#")
                    && stack.get(stack.size() - 2).equals("#")) {
                stack.remove(stack.size() - 1); // 弹出栈顶的两个 '#'
                stack.remove(stack.size() - 1);

                // 如果此时栈为空，则当前序列无法构成有效二叉树
                if (stack.isEmpty()) return false;

                stack.remove(stack.size() - 1); // 弹出父节点
                stack.add("#");                 // 压入 '#' 表示该节点的子树已处理完
            }
        }

        // 最终栈只应剩下一个 '#'，说明可构成有效二叉树
        return stack.size() == 1 && stack.get(0).equals("#");
    }
}
