// 211. Design Add and Search Words Data Structure
import java.util.*;

class TrieNode211 {
    TrieNode211[] children = new TrieNode211[26];
    boolean last = false;
}

class WordDictionary {
    private TrieNode211 root;

    public WordDictionary() {
        root = new TrieNode211();
    }

    public void addWord(String word) {
        TrieNode211 cur = root;
        for (char c : word.toCharArray()) {
            int idx = c - 'a';
            if (cur.children[idx] == null) cur.children[idx] = new TrieNode211();
            cur = cur.children[idx];
        }
        cur.last = true;
    }

    public boolean search(String word) {
        // words 保存当前层候选节点集合，逐字符扩展。
        List<TrieNode211> words = new ArrayList<>();
        words.add(root);
        for (char c : word.toCharArray()) {
            List<TrieNode211> next = new ArrayList<>();
            if (c == '.') {
                for (TrieNode211 node : words)
                    for (int i = 0; i < 26; i++)
                        if (node.children[i] != null) next.add(node.children[i]);
            } else {
                int idx = c - 'a';
                for (TrieNode211 node : words)
                    if (node.children[idx] != null) next.add(node.children[idx]);
            }
            words = next;
        }
        for (TrieNode211 node : words) if (node.last) return true;
        return false;
    }
}
