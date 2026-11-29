// 1233. Remove Sub-Folders from the Filesystem
package sol

// removeSubfolders 删除所有作为其它文件夹子文件夹的文件夹
func removeSubfolders(folder []string) []string {
    // 使用集合存储所有文件夹，以提高查找效率
    st := map[string]bool{}
    for _, f := range folder {
        st[f] = true
    }

    // 遍历每个文件夹，检查其某个父路径是否也在集合中
    for _, f := range folder {
        removed := false
        for i := 0; i < len(f); i++ {
            if f[i] != '/' {
                continue
            }
            if i == 0 {
                continue // 空前缀跳过；整体 p != f 由边界自然排除
            }
            if st[f[:i]] {
                removed = true
                break
            }
        }
        if removed {
            delete(st, f) // st.discard(f)
        }
    }

    // 返回最终的不包含子文件夹的文件夹列表
    res := make([]string, 0, len(st))
    for f := range st {
        res = append(res, f)
    }
    return res
}
