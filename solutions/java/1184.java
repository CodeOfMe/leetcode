// 1184. Distance Between Bus Stops
import java.util.*;
class Solution {
    public int distanceBetweenBusStops(int[] distance, int start, int destination) {
        int a = Math.min(start, destination), b = Math.max(start, destination);
        int clockwise = 0, total = 0;
        for (int i = 0; i < distance.length; i++) {
            total += distance[i];
            if (i >= a && i < b) clockwise += distance[i];
        }
        return Math.min(clockwise, total - clockwise);
    }
}
