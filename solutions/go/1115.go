// 1115. Print FooBar Alternately
package sol

// FooBar 用两个 channel 信号量交替执行 foo 与 bar，共循环 n 次。
type FooBar struct {
    n int
    f chan struct{} // foo 信号量，初始可用
    b chan struct{} // bar 信号量，初始阻塞
}

// NewFooBar 初始化，n 为循环次数。
func NewFooBar(n int) *FooBar {
    fb := &FooBar{
        n: n,
        f: make(chan struct{}, 1),
        b: make(chan struct{}, 1),
    }
    fb.f <- struct{}{} // foo 先可执行
    return fb
}

// foo 输出 "foo"，然后发布 bar 信号。
func (fb *FooBar) foo(printFoo func()) {
    for i := 0; i < fb.n; i++ {
        <-fb.f
        printFoo()
        fb.b <- struct{}{}
    }
}

// bar 输出 "bar"，然后发布 foo 信号。
func (fb *FooBar) bar(printBar func()) {
    for i := 0; i < fb.n; i++ {
        <-fb.b
        printBar()
        fb.f <- struct{}{}
    }
}
