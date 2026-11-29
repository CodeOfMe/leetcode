// 1032. Stream of Characters
import java.util.*;
class StreamChecker {
    // 前向 Trie 节点，end 标记单词结尾（对应 Python 里的 '#'）
    static class Node {
        Node[] next = new Node[26];
        boolean end;
    }

    Node root = new Node();
    List<Node> waiting = new ArrayList<>();   // 当前正在匹配的节点集合

    public StreamChecker(String[] words) {
        for (String w : words) {              // 构建 Trie 树并插入所有单词
            Node cur = root;
            for (int k = 0; k < w.length(); k++) {
                int idx = w.charAt(k) - 'a';
                if (cur.next[idx] == null) cur.next[idx] = new Node();
                cur = cur.next[idx];
            }
            cur.end = true;
        }
    }

    public boolean query(char letter) {
        int idx = letter - 'a';
        // waiting = [node[letter] for node in waiting + [trie] if letter in node]
        List<Node> nw = new ArrayList<>();
        for (Node nd : waiting) {
            if (nd.next[idx] != null) nw.add(nd.next[idx]);
        }
        if (root.next[idx] != null) nw.add(root.next[idx]);
        waiting = nw;
        for (Node nd : waiting) {             // any("#" in node)
            if (nd.end) return true;
        }
        return false;
    }
}
