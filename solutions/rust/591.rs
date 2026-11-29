// 591. Tag Value Validator
impl Solution {
    const CDATA_BEGIN: &'static str = "![CDATA[";
    const CDATA_END: &'static str = "]]>";

    // 收集从索引 i 开始的标签内容；遇到 '>' 结束，返回 None 表示未遇到
    fn collect_tag(s: &str, i: usize) -> Option<String> {
        let n = s.len();
        let bytes = s.as_bytes();
        let mut j = i;
        while j < n {
            if bytes[j] == b'>' {
                break;
            }
            j += 1;
        }
        if j == n {
            return None; // 未遇到 '>'
        }
        Some(s[i + 1..j].to_string())
    }

    // 判断 tag 是否有效：长度 1..9 且仅含大写字母
    fn valid_tag(tag: &str) -> bool {
        if tag.len() < 1 || tag.len() > 9 {
            return false;
        }
        tag.bytes().all(|c| c >= b'A' && c <= b'Z')
    }

    pub fn is_valid(s: String) -> bool {
        let cdata_begin = Self::CDATA_BEGIN;
        let cdata_end = Self::CDATA_END;
        let mut s = s;

        // 检查输入格式
        if s.is_empty() || !s.starts_with('<') {
            return false;
        }

        let mut tag = match Self::collect_tag(&s, 0) {
            Some(t) => t,
            None => return false,
        };
        // 必须以 <tag> 开头、</tag> 结尾，且外层标签合法
        if !s.starts_with(&format!("<{}>", tag))
            || !s.ends_with(&format!("</{}>", tag))
            || !Self::valid_tag(&tag)
        {
            return false;
        }

        // 去除已验证的起始和结束标签（对齐 Python 的宽松切片：越界则为空串）
        let start = tag.len() + 2;
        let stop = s.len() as i64 - (tag.len() as i64 + 3);
        let stop = if stop < 0 { 0 } else { stop as usize };
        s = if start < stop {
            s[start..stop].to_string()
        } else {
            String::new()
        };

        let mut i = 0usize;
        let mut stack: Vec<String> = Vec::new();
        while i < s.len() {
            if s.as_bytes()[i] == b'<' {
                tag = match Self::collect_tag(&s, i) {
                    Some(t) => t,
                    None => return false,
                };
                if tag.starts_with(cdata_begin) {
                    // 检查 CDATA 区段
                    while i < s.len() && !s[i..].starts_with(cdata_end) {
                        i += 1;
                    }
                    if !s[i..].starts_with(cdata_end) {
                        return false;
                    }
                    i += 2;
                } else if tag.starts_with('/') {
                    // 检查结束标签
                    tag = tag[1..].to_string();
                    if !Self::valid_tag(&tag) || stack.last().map(|t| t.as_str()) != Some(tag.as_str()) {
                        return false;
                    }
                    stack.pop();
                } else {
                    // 添加新的开始标签
                    if !Self::valid_tag(&tag) {
                        return false;
                    }
                    stack.push(tag.clone());
                }
            }
            i += 1;
        }
        // 栈为空表示所有标签都正确闭合
        stack.is_empty()
    }
}
