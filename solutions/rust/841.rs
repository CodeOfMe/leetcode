// 841. Keys and Rooms
impl Solution {
    pub fn can_visit_all_rooms(rooms: Vec<Vec<i32>>) -> bool {
        // pool = 未访问房间集合，等价于未访问计数
        let n = rooms.len();
        let mut visited = vec![false; n];
        let mut stack: Vec<usize> = vec![0];
        let mut remain = n as i32;
        while let Some(cur) = stack.pop() {
            if !visited[cur] {
                // pool.discard(当前)
                visited[cur] = true;
                remain -= 1;
            }
            for &nex in &rooms[cur] {
                let nx = nex as usize;
                if !visited[nx] {
                    // nex 仍在 pool 才入栈
                    stack.push(nx);
                }
            }
        }
        remain == 0
    }
}
