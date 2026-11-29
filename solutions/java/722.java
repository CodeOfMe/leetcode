// 722. Remove Comments
import java.util.*;
class Solution {
    public List<String> removeComments(List<String> source) {
        // 初始化结果列表，块注释标志，当前行是否在注释中以及块注释开始位置
        List<String> res = new ArrayList<>();
        boolean block = false, cont = false;
        int blockStart = -1;
        String cache = "";

        for (String line : source) { // 遍历每一行代码
            if (!cont) cache = ""; // 如果当前行不是在多行块注释中，则初始化缓存

            for (int i = 0; i < line.length(); i++) { // 遍历当前行中的每个字符
                char c = line.charAt(i);
                if (!block) {
                    cache += c; // 当前不在块注释中，将字符添加到缓存
                }

                String tail = cache.length() >= 2 ? cache.substring(cache.length() - 2) : cache;
                if (tail.equals("//")) { // 如果缓存的最后两个字符是单行注释
                    cache = cache.substring(0, cache.length() - 2); // 去掉注释部分并跳出循环
                    break;
                } else if (tail.equals("/*")) {
                    blockStart = i;
                    cache = cache.substring(0, cache.length() - 2);
                    block = true; // 找到块注释开始位置，更新缓存和块注释标志
                } else {
                    // 如果找到块注释结束符且起始位置已确定
                    boolean end = false;
                    if (i - 1 >= 0) {
                        end = line.substring(i - 1, i + 1).equals("*/") && blockStart < i - 1;
                    }
                    if (end) {
                        block = false; // 结束块注释状态
                    }
                }
            }

            if (!block) {
                // 当前行没有在多行块注释中，将缓存添加到结果列表中
                if (!cache.isEmpty()) res.add(cache);
            } else { // 如果当前行在多行块注释中，则保持状态并重置块注释开始位置
                cont = true;
                blockStart = -1;
            }
        }

        return res; // 返回处理后的代码列表
    }
}
