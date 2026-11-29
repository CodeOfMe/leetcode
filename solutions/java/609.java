// 609. Duplicate File in System
import java.util.*;
class Solution {
    // 查找重复文件：用哈希表把相同内容的文件路径归到一起，返回长度>1的组。
    public List<List<String>> findDuplicate(List<String> paths) {
        Map<String, List<String>> dic = new HashMap<>();   // content -> 完整路径列表
        for (String path : paths) {
            // 分割路径字符串：root 是根目录，其余是文件名(内容)
            String[] parts = path.split(" ");
            String root = parts[0];
            for (int i = 1; i < parts.length; i++) {
                String file = parts[i];
                // 拆分文件名和内容： name(content)
                int paren = file.indexOf('(');
                String name = file.substring(0, paren);
                String content = file.substring(paren + 1, file.length() - 1);   // 去除尾部 ')'
                dic.computeIfAbsent(content, k -> new ArrayList<>()).add(root + "/" + name);
            }
        }
        List<List<String>> res = new ArrayList<>();
        for (List<String> v : dic.values())
            if (v.size() > 1) res.add(v);   // 返回所有重复文件列表
        return res;
    }
}
