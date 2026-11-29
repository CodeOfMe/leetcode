// 735. Asteroid Collision
#include "common.h"
class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> st;  // 用栈模拟碰撞过程
        for (int asteroid : asteroids) {
            st.push_back(asteroid);
            // 栈内至少两个且左正右负时持续检查碰撞
            while (st.size() > 1 && st[st.size() - 2] > 0 && st[st.size() - 1] < 0) {
                int right = st.back();
                int left = st[st.size() - 2];
                if (abs(right) > left) {
                    // 右侧绝对值更大，左侧被摧毁
                    st.erase(st.end() - 2);
                } else if (abs(right) == left) {
                    // 大小相等，双双湮灭
                    st.erase(st.end() - 2);
                    st.pop_back();
                } else {
                    // 否则右侧被摧毁
                    st.pop_back();
                }
            }
        }
        return st;
    }
};
