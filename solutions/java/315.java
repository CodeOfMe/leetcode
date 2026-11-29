// 315. Count of Smaller Numbers After Self
import java.util.*;
import java.util.stream.*;
class Solution {
    // Faithful port of the bisect solution: keep a sorted list r, insert from right to left,
    // and the insertion position is the count of seen (right-side) values smaller than it. O(n^2).
    public List<Integer> countSmaller(int[] nums) {
        List<Integer> r = new ArrayList<>();  // Sorted list of seen values
        // Traverse from back to front, keeping relative order during insertion sort
        for (int i = nums.length - 1; i >= 0; i--) {
            // bisect.insort: Collections.binarySearch returns (-(insertion point) - 1) when not found,
            // i.e. the same semantics as bisect_left
            int pos = Collections.binarySearch(r, nums[i]);
            if (pos < 0) pos = -pos - 1;
            r.add(pos, nums[i]);
            // bisect_left: the new position index is the count of smaller elements
            nums[i] = pos;
        }
        return Arrays.stream(nums).boxed().collect(Collectors.toList());
    }
}
