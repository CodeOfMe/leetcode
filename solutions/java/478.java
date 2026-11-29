// 478. Random Point in a Circle
import java.util.*;
class Solution {
    double x, y, r;

    public Solution(double radius, double x_center, double y_center) {
        x = x_center; y = y_center; r = radius;
    }

    // 均匀角度 + sqrt 保证圆内均匀分布
    public double[] randPoint() {
        double angle = Math.random() * 2.0 * Math.PI; // random.uniform(0, 2*pi)
        double scale = Math.sqrt(Math.random());      // sqrt(random.uniform(0,1))
        return new double[]{x + r * scale * Math.cos(angle), y + r * scale * Math.sin(angle)};
    }
}
