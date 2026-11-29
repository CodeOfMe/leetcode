// 551. Student Attendance Record I
#include "common.h"

// 检查学生出勤记录是否合格：包含 "LLL" 或 'A' 出现超过一次即不合格
bool checkRecord(char* s) {
    int aCount = 0;
    int lRun = 0;
    for (char* p = s; *p; p++) {
        if (*p == 'A') {
            aCount++;
            if (aCount > 1) return false;
            lRun = 0;
        } else if (*p == 'L') {
            lRun++;
            if (lRun >= 3) return false;  // 等价于出现 "LLL"
        } else {
            lRun = 0;
        }
    }
    return true;
}
