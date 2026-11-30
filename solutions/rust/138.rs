// 138. Copy List with Random Pointer
use std::cell::RefCell;
use std::collections::HashMap;
use std::rc::Rc;

// 本题节点带 random 指针，自行给出最小定义
#[derive(Debug)]
pub struct Node {
    pub val: i32,
    pub next: Option<Rc<RefCell<Node>>>,
    pub random: Option<Rc<RefCell<Node>>>,
}

impl Solution {
    // 复制随机链表：用字典存储新旧节点映射，懒创建新节点
    pub fn copy_random_list(head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        // 使用字典存储新旧节点的映射关系（按原节点的 Rc 地址作键）
        let mut dic: HashMap<usize, Rc<RefCell<Node>>> = HashMap::new();

        // 懒创建：若 key 对应的新节点不存在则新建一个空节点，返回其映射
        fn get(dic: &mut HashMap<usize, Rc<RefCell<Node>>>, key: &Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
            match key {
                None => None,
                Some(k) => {
                    let addr = Rc::as_ptr(k) as usize;
                    if let Some(v) = dic.get(&addr) {
                        return Some(v.clone());
                    }
                    let fresh = Rc::new(RefCell::new(Node { val: 0, next: None, random: None }));
                    dic.insert(addr, fresh.clone());
                    Some(fresh)
                }
            }
        }

        // 遍历原链表构建新的链表结构
        let mut n = head.clone();
        while let Some(cur) = n {
            let nn = get(&mut dic, &Some(cur.clone())).unwrap();
            // 设置新节点的值、next 和 random 属性
            let next = cur.borrow().next.clone();
            let random = cur.borrow().random.clone();
            let val = cur.borrow().val;
            nn.borrow_mut().val = val;
            nn.borrow_mut().next = get(&mut dic, &next);
            nn.borrow_mut().random = get(&mut dic, &random);
            n = next;
        }
        get(&mut dic, &head) // 返回复制后的链表头节点
    }
}
