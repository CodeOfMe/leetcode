// 478. Random Point in a Circle
#include "common.h"
#include <stdlib.h>

// 保存圆心与半径；randPoint 用均匀半径 + 均匀角度 + sqrt 保证圆内均匀分布
typedef struct {
    double x, y, r;
} Solution;

Solution* solutionCreate(double radius, double x_center, double y_center) {
    Solution* obj = (Solution*)malloc(sizeof(Solution));
    obj->x = x_center; obj->y = y_center; obj->r = radius;
    return obj;
}

double* solutionRandPoint(Solution* obj, int* returnSize) {
    double* res = (double*)malloc(sizeof(double) * 2);
    // Python 里还算了 r=uniform(0,r) 但实际未使用，这里省略
    double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;  // random.uniform(0, 2*pi)
    double scale = sqrt((double)rand() / RAND_MAX);           // sqrt(random.uniform(0,1))
    res[0] = obj->x + obj->r * scale * cos(angle);
    res[1] = obj->y + obj->r * scale * sin(angle);
    *returnSize = 2;
    return res;
}

void solutionFree(Solution* obj) {
    free(obj);
}
