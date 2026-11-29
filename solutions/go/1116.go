// 1116. Print Zero Even Odd
package sol

// ZeroEvenOdd 用三个 channel 信号量协调 zero/even/odd，交替打印 0 与递增减数。
type ZeroEvenOdd struct {
    n   int
    z   chan struct{} // zero 信号量，初始可用
    e   chan struct{} // even 信号量，初始阻塞
    o   chan struct{} // odd 信号量，初始阻塞
    cur int           // 当前要打印的数值序号
}

// NewZeroEvenOdd 初始化，n 为最大数值。
func NewZeroEvenOdd(n int) *ZeroEvenOdd {
    zeo := &ZeroEvenOdd{
        n:   n,
        z:   make(chan struct{}, 1),
        e:   make(chan struct{}, 1),
        o:   make(chan struct{}, 1),
        cur: 1,
    }
    zeo.z <- struct{}{} // 首次执行 zero
    return zeo
}

// zero 打印 0，然后按 cur 奇偶放行 odd 或 even。
func (zeo *ZeroEvenOdd) zero(printNumber func(int)) {
    for i := 0; i < zeo.n; i++ {
        <-zeo.z
        printNumber(0)
        if zeo.cur%2 == 1 {
            zeo.o <- struct{}{}
        } else {
            zeo.e <- struct{}{}
        }
    }
}

// even 打印偶数，打印完放行 zero。
func (zeo *ZeroEvenOdd) even(printNumber func(int)) {
    for i := 0; i < zeo.n/2; i++ {
        <-zeo.e
        printNumber(zeo.cur)
        zeo.cur++
        zeo.z <- struct{}{}
    }
}

// odd 打印奇数，打印完放行 zero。
func (zeo *ZeroEvenOdd) odd(printNumber func(int)) {
    for i := 0; i < zeo.n/2+zeo.n%2; i++ {
        <-zeo.o
        printNumber(zeo.cur)
        zeo.cur++
        zeo.z <- struct{}{}
    }
}
