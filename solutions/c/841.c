// 841. Keys and Rooms
#include "common.h"

bool canVisitAllRooms(int** rooms, int roomsSize, int* roomsColSize) {
    // pool = 未访问房间集合，初值 {0..n-1}，用 visited 数组等价表达
    char* visited = (char*)calloc((size_t)roomsSize, 1);
    int* stack = (int*)malloc(sizeof(int) * (size_t)(roomsSize > 0 ? roomsSize : 1));
    int top = 0;
    int remain = roomsSize;  // 对应 pool 的大小
    stack[top++] = 0;
    while (top > 0) {
        int cur = stack[top - 1];
        top--;
        if (!visited[cur]) { visited[cur] = 1; remain--; }  // pool.discard(当前)
        for (int k = 0; k < roomsColSize[cur]; k++) {
            int nex = rooms[cur][k];
            if (!visited[nex]) stack[top++] = nex;          // nex in pool 才入栈
        }
    }
    free(visited); free(stack);
    return remain == 0;
}
