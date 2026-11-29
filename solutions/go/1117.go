// 1117. Building H2O
package sol

// H2O 用 channel 信号量协调氢氧原子：每分子先放行 2 个氢，再放行 1 个氧。
type H2O struct {
    hGate    chan struct{} // 容量 2，限制每周期最多 2 个氢先释放
    hRelease chan struct{} // 氢释放计数，满 2 个才允许氧释放
}

// NewH2O 初始化：hGate 预放 2 个令牌。
func NewH2O() *H2O {
    h := &H2O{
        hGate:    make(chan struct{}, 2),
        hRelease: make(chan struct{}, 2),
    }
    h.hGate <- struct{}{}
    h.hGate <- struct{}{}
    return h
}

// hydrogen 释放一个氢原子，并向氧信号量报告。
func (h *H2O) hydrogen(releaseHydrogen func()) {
    <-h.hGate
    releaseHydrogen()
    h.hRelease <- struct{}{}
}

// oxygen 等待两个氢释放完毕后释放一个氧，随后重置两个氢的闸门。
func (h *H2O) oxygen(releaseOxygen func()) {
    <-h.hRelease
    <-h.hRelease
    releaseOxygen()
    h.hGate <- struct{}{}
    h.hGate <- struct{}{}
}
