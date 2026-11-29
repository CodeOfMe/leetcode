// 649. Dota2 Senate
package sol

// predictPartyVictory 逐轮模拟：banR/banD 记录 R/D 阵营需禁掉对方的剩余次数
func predictPartyVictory(senate string) string {
	banR, banD := 0, 0
	cur := senate
	for {
		rCnt, dCnt := 0, 0
		nxt := []byte{}
		for i := 0; i < len(cur); i++ {
			s := cur[i]
			if s == 'R' {
				rCnt++
				if banR > 0 {
					banR--
				} else {
					banD++
					dCnt--
					nxt = append(nxt, s)
				}
			} else if s == 'D' {
				dCnt++
				if banD > 0 {
					banD--
				} else {
					banR++
					rCnt--
					nxt = append(nxt, s)
				}
			}
		}
		if dCnt < 0 && 0 < rCnt {
			return "Radiant"
		}
		if rCnt < 0 && 0 < dCnt {
			return "Dire"
		}
		cur = string(nxt)
	}
}
