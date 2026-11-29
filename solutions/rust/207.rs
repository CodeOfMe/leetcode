// 207. Course Schedule
// 三色 DFS 检测环：-1 未访问，0 正在访问，1 已完全访问。
impl Solution {
    pub fn can_finish(num_courses: i32, prerequisites: Vec<Vec<i32>>) -> bool {
        let n = num_courses as usize;
        let mut route: Vec<Vec<usize>> = vec![Vec::new(); n];
        for p in &prerequisites {
            route[p[1] as usize].push(p[0] as usize);
        }
        let mut visited = vec![-1i8; n];
        for i in 0..n {
            if visited[i] == -1 && Self::cycle(i, &route, &mut visited) {
                return false;
            }
        }
        true
    }

    fn cycle(course: usize, route: &Vec<Vec<usize>>, visited: &mut Vec<i8>) -> bool {
        visited[course] = 0;
        for &nxt in &route[course] {
            if visited[nxt] == 0 || (visited[nxt] == -1 && Self::cycle(nxt, route, visited)) {
                return true;
            }
        }
        visited[course] = 1;
        false
    }
}
