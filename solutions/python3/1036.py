
class Solution:
    def isEscapePossible(self, blocked: List[List[int]], source: List[int], target: List[int]) -> bool:
        """
        判断是否可以从 source 逃到 target，给定被阻塞的区域 blocked。

        思路：blocked 至多 200 个格子，它们最多能围住 blocked*(blocked-1)/2 个格子
        （贴着角落排成一条斜线时围住的面积最大）。于是从 source 做 BFS：
        - 若碰到 target，说明这一侧可达；
        - 若访问过的格子数超过上面这个上限，说明 source 没有被围死，可以逃出去；
        - 否则 BFS 在上限内耗尽，source 被围住，返回 False。
        对 target 同样再做一次，两侧都安全才返回 True。
        """
        if not blocked:
            return True  # 没有被阻塞的格子，直接可达

        blocked = set(map(tuple, blocked))
        limit = len(blocked) * (len(blocked) - 1) // 2  # 最多能被围住的格子数

        def check(start, end):
            """检查从 start 出发能否到达 end，或 start 未被围住。"""
            if start == end:
                return True
            si, sj = start
            ti, tj = end
            q = collections.deque([(si, sj)])
            vis = {(si, sj)}
            while q:
                i, j = q.popleft()
                for x, y in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
                    if 0 <= x < 10 ** 6 and 0 <= y < 10 ** 6 and \
                       (x, y) not in vis and (x, y) not in blocked:
                        if (x, y) == (ti, tj):
                            return True  # 到达目标点
                        vis.add((x, y))
                        q.append((x, y))
                if len(vis) > limit:
                    return True  # 访问范围超过可围住上限，说明没被围死
            return False  # BFS 在上限内耗尽，被围住

        return check(tuple(source), tuple(target)) and check(tuple(target), tuple(source))
