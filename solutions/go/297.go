// 297. Serialize and Deserialize Binary Tree
package sol

// TreeNode 二叉树节点。
type TreeNode297 struct {
	Val   int
	Left  *TreeNode297
	Right *TreeNode297
}

// Codec 序列化器：层序 BFS，与 Python 串格式一致。
type Codec297 struct{}

// serialize 遇空节点写 "null#"，否则写 "val#"。
func (c *Codec297) serialize297(root *TreeNode297) string {
	if root == nil {
		return ""
	}
	s := ""
	q := []*TreeNode297{root}
	for len(q) > 0 {
		node := q[0]
		q = q[1:]
		if node == nil {
			s += "null#"
		} else {
			s += itoa297(node.Val) + "#"
			q = append(q, node.Left, node.Right)
		}
	}
	return s
}

// deserialize 按 '#' 切分后按层序重建。
func (c *Codec297) deserialize297(data string) *TreeNode297 {
	if data == "" {
		return nil
	}
	var tok []string
	cur := []byte{}
	for i := 0; i < len(data); i++ {
		if data[i] == '#' {
			tok = append(tok, string(cur))
			cur = cur[:0]
		} else {
			cur = append(cur, data[i])
		}
	}
	p := 0
	root := &TreeNode297{Val: atoi297(tok[p])}
	p++
	q := []*TreeNode297{root}
	for len(q) > 0 {
		node := q[0]
		q = q[1:]
		l := tok[p]
		r := tok[p+1]
		p += 2
		if l != "null" {
			node.Left = &TreeNode297{Val: atoi297(l)}
			q = append(q, node.Left)
		}
		if r != "null" {
			node.Right = &TreeNode297{Val: atoi297(r)}
			q = append(q, node.Right)
		}
	}
	return root
}

func itoa297(x int) string {
	if x == 0 {
		return "0"
	}
	neg := x < 0
	if neg {
		x = -x
	}
	var b []byte
	for x > 0 {
		b = append(b, byte('0'+x%10))
		x /= 10
	}
	if neg {
		b = append(b, '-')
	}
	for i, j := 0, len(b)-1; i < j; i, j = i+1, j-1 {
		b[i], b[j] = b[j], b[i]
	}
	return string(b)
}

func atoi297(s string) int {
	i, sign := 0, 1
	if len(s) > 0 && (s[0] == '-' || s[0] == '+') {
		if s[0] == '-' {
			sign = -1
		}
		i = 1
	}
	n := 0
	for ; i < len(s); i++ {
		n = n*10 + int(s[i]-'0')
	}
	return sign * n
}
