// 1184. Distance Between Bus Stops
impl Solution {
    pub fn distance_between_bus_stops(distance: Vec<i32>, start: i32, destination: i32) -> i32 {
        let (a, b) = if start < destination { (start, destination) } else { (destination, start) };
        let mut clockwise = 0;
        let mut total = 0;
        for i in 0..distance.len() {
            total += distance[i];
            if (i as i32) >= a && (i as i32) < b {
                clockwise += distance[i];
            }
        }
        clockwise.min(total - clockwise)
    }
}
