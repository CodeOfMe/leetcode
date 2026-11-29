// 780. Reaching Points
package sol

func reachingPoints(sx int, sy int, tx int, ty int) bool {
	// 当 sx < tx 且 sy < ty 时，用取模操作快速缩小 tx 与 ty。
	for sx < tx && sy < ty {
		if tx > ty {
			tx %= ty
		} else {
			ty %= tx
		}
	}
	// 检查最终是否满足：tx==sx 且 (ty-sy) 能被 sx 整除，或 ty==sy 且 (tx-sx) 能被 sy 整除。
	return (sx == tx && (ty-sy)%sx == 0) || (sy == ty && (tx-sx)%sy == 0)
}
