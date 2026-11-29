// 1114. Print in Order
package sol

import "sync"

// Foo 用两个 channel 信号量保证 first -> second -> third 的执行顺序。
type Foo struct {
    once          sync.Once
    two, three    chan struct{}
}

// ensure 惰性初始化信号量，使零值 Foo 也可用。
func (f *Foo) ensure() {
    f.once.Do(func() {
        f.two = make(chan struct{}, 1)
        f.three = make(chan struct{}, 1)
    })
}

// first 打印 "first"，随后放行 second。
func (f *Foo) first(printFirst func()) {
    f.ensure()
    printFirst()
    f.two <- struct{}{}
}

// second 等待 first 完成后打印 "second"，随后放行 third。
func (f *Foo) second(printSecond func()) {
    f.ensure()
    <-f.two
    printSecond()
    f.three <- struct{}{}
}

// third 等待 second 完成后打印 "third"。
func (f *Foo) third(printThird func()) {
    f.ensure()
    <-f.three
    printThird()
}
