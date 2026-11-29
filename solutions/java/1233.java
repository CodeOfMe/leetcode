// 1233. Remove Sub-Folders from the Filesystem
import java.util.*;
class Solution {
    public List<String> removeSubfolders(String[] folder) {
        // 使用集合存储所有文件夹，以提高查找效率
        Set<String> st = new HashSet<>(Arrays.asList(folder));

        // 遍历每个文件夹，检查其某个父路径是否也在集合中
        for (String f : folder) {
            boolean removed = false;
            for (int i = 0; i < f.length(); i++) {
                if (f.charAt(i) != '/') continue;
                if (i == 0) continue;             // 空前缀跳过；整体 p != f 由边界自然排除
                if (st.contains(f.substring(0, i))) { removed = true; break; }
            }
            if (removed) st.remove(f);            // st.discard(f)
        }

        // 返回最终的不包含子文件夹的文件夹列表
        return new ArrayList<>(st);
    }
}
