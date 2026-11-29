// 1108. Defanging an IP Address
import java.util.*;
class Solution {
    public String defangIPaddr(String address) {
        // 把 "." 替换为 "[.]"
        return address.replaceAll("\\.", "\\[\\.\\]");
    }
}
