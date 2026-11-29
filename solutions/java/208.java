// 208. Implement Trie (Prefix Tree)
import java.util.*;

class TrieNode {
    TrieNode[] children = new TrieNode[26];
    boolean last = false;
}

class Trie {
    private TrieNode root;

    // move: 沿 word 下行；mode 1 插入、2 查找单词、3 查找前缀。
    private boolean move(String word, int mode) {
        TrieNode cur = root;
        for (char c : word.toCharArray()) {
            int idx = c - 'a';
            if (cur.children[idx] == null) {
                if (mode != 1) return false;
                cur.children[idx] = new TrieNode();
            }
            cur = cur.children[idx];
        }
        if (mode == 1) { cur.last = true; return true; }
        return mode == 3 || cur.last;
    }

    public Trie() {
        root = new TrieNode();
    }

    public void insert(String word) { move(word, 1); }
    public boolean search(String word) { return move(word, 2); }
    public boolean startsWith(String prefix) { return move(prefix, 3); }
}
