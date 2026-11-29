// 478. Random Point in a Circle
package sol

import (
	"math"
	"math/rand"
)

// 保存圆心与半径；randPoint 用均匀角度 + sqrt 保证圆内均匀分布
type sol478 struct {
	x, y, r float64
}

func CircleConstructor(radius float64, x_center float64, y_center float64) sol478 {
	return sol478{x: x_center, y: y_center, r: radius}
}

func (this *sol478) RandPoint() []float64 {
	angle := rand.Float64() * 2.0 * math.Pi // random.uniform(0, 2*pi)
	scale := math.Sqrt(rand.Float64())      // sqrt(random.uniform(0,1))
	return []float64{this.x + this.r*scale*math.Cos(angle), this.y + this.r*scale*math.Sin(angle)}
}
