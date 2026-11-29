// 722. Remove Comments
package sol

func removeComments(source []string) []string {
	// 初始化结果列表，块注释标志，当前行是否延续自块注释以及块注释开始位置
	res := []string{}
	block, cont := false, false
	blockStart := -1
	cache := ""

	for _, line := range source { // 遍历每一行代码
		if !cont {
			cache = "" // 如果当前行不是延续自块注释，则初始化缓存
		}

		for i := 0; i < len(line); i++ { // 遍历当前行中的每个字符
			c := line[i]
			if !block {
				cache += string(c) // 当前不在块注释中，将字符添加到缓存
			}

			if len(cache) >= 2 && cache[len(cache)-2:] == "//" { // 缓存末尾为单行注释
				cache = cache[:len(cache)-2] // 去掉注释部分并跳出循环
				break
			} else if len(cache) >= 2 && cache[len(cache)-2:] == "/*" {
				// 找到块注释开始位置，更新缓存和块注释标志
				blockStart = i
				cache = cache[:len(cache)-2]
				block = true
			} else if i >= 1 && line[i-1:i+1] == "*/" && blockStart < i-1 {
				// 找到块注释结束符且起始位置已确定，结束块注释状态
				block = false
			}
		}

		if !block {
			// 当前行没有延续到块注释，将缓存添加到结果列表中
			if len(cache) > 0 {
				res = append(res, cache)
			}
		} else {
			// 仍处在块注释中，保持状态并重置块注释开始位置
			cont = true
			blockStart = -1
		}
	}

	return res
}
