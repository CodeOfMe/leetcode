// 913. Cat and Mouse
// 忠实移植 Python 的递归 + 记忆化，-1 未知 / 0 假 / 1 真
impl Solution {
    fn contains(lst: &Vec<i32>, v: i32) -> bool {
        lst.iter().any(|&x| x == v)
    }

    fn is_mouse_win(graph: &Vec<Vec<i32>>, mouse: usize, cat: usize,
                    mouse_visited: &mut Vec<bool>,
                    mouse_win_map: &mut Vec<Vec<i32>>) -> bool {
        if mouse == 0 { return true; }
        if mouse_win_map[mouse][cat] != -1 { return mouse_win_map[mouse][cat] == 1; }
        mouse_visited[mouse] = true;
        for mi in 0..graph[mouse].len() {
            let mouse_move = graph[mouse][mi] as usize;
            if mouse_move == 0 || (!Self::contains(&graph[cat], mouse_move as i32) && mouse_move != cat) {
                if !mouse_visited[mouse_move] {
                    let mut flag = true;
                    for ci in 0..graph[cat].len() {
                        let cat_move = graph[cat][ci] as usize;
                        if cat_move != 0 && !Self::is_mouse_win(graph, mouse_move, cat_move, mouse_visited, mouse_win_map) {
                            flag = false; break;
                        }
                    }
                    if flag {
                        mouse_visited[mouse] = false;
                        mouse_win_map[mouse][cat] = 1;
                        return true;
                    }
                }
            }
        }
        mouse_visited[mouse] = false;
        mouse_win_map[mouse][cat] = 0;
        false
    }

    fn is_cat_win(graph: &Vec<Vec<i32>>, mouse: usize, cat: usize,
                  cat_visited: &mut Vec<bool>,
                  cat_win_map: &mut Vec<Vec<i32>>) -> bool {
        if mouse == 0 { return false; }
        if cat_win_map[mouse][cat] != -1 { return cat_win_map[mouse][cat] == 1; }
        cat_visited[cat] = true;
        for mi in 0..graph[mouse].len() {
            let mouse_move = graph[mouse][mi] as usize;
            if mouse_move == 0 || (!Self::contains(&graph[cat], mouse_move as i32) && mouse_move != cat) {
                let mut flag = true;
                for ci in 0..graph[cat].len() {
                    let cat_move = graph[cat][ci] as usize;
                    if cat_move != 0 && !cat_visited[cat_move]
                        && !Self::is_cat_win(graph, mouse_move, cat_move, cat_visited, cat_win_map) {
                        flag = false; break;
                    }
                }
                if !flag {
                    cat_visited[cat] = false;
                    cat_win_map[mouse][cat] = 0;
                    return false;
                }
            }
        }
        cat_visited[cat] = false;
        cat_win_map[mouse][cat] = 1;
        true
    }

    pub fn cat_mouse_game(graph: Vec<Vec<i32>>) -> i32 {
        let n = graph.len();
        let mut mouse_visited = vec![false; n];
        let mut cat_visited = vec![false; n];
        let mut mouse_win_map = vec![vec![-1i32; n]; n];
        let mut cat_win_map = vec![vec![-1i32; n]; n];
        if Self::is_mouse_win(&graph, 1, 2, &mut mouse_visited, &mut mouse_win_map) { 1 }
        else if Self::is_cat_win(&graph, 1, 2, &mut cat_visited, &mut cat_win_map) { 2 }
        else { 0 }
    }
}
