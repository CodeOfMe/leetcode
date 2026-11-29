// 492. Construct the Rectangle
import java.util.*;
class Solution {
    public int[] constructRectangle(int area) {
        // 从平方根出发减小宽 w，直到整除 area，此时 l = area / w 最接近。
        int s = (int) Math.sqrt(area);
        int l = s, w = s;
        while (l * w != area) {
            if (area % w == 0) l = area / w;
            else w -= 1;
        }
        return new int[]{l, w};
    }
}
