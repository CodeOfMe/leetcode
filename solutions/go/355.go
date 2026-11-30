// 355. Twitter
package sol

import "sort"

type twTweet struct {
	order   int
	user    int
	tweetId int
}

// Twitter 用全局递减序号记录推文顺序，忠实还原 Python 的排序思路
type Twitter struct {
	tweets    []twTweet
	following map[int]map[int]bool
	order     int
}

func Constructor() Twitter {
	return Twitter{
		tweets:    []twTweet{},
		following: map[int]map[int]bool{},
		order:     0,
	}
}

// PostTweet 发布一条新推文
func (t *Twitter) PostTweet(userId int, tweetId int) {
	t.tweets = append(t.tweets, twTweet{t.order, userId, tweetId})
	t.order -= 1
}

// GetNewsFeed 获取用户最新十条推文
func (t *Twitter) GetNewsFeed(userId int) []int {
	pool := []twTweet{}
	for _, tw := range t.tweets {
		if tw.user == userId || t.following[userId][tw.user] {
			pool = append(pool, tw)
		}
	}
	sort.Slice(pool, func(i, j int) bool { return pool[i].order < pool[j].order })
	res := []int{}
	for i := 0; i < len(pool) && i < 10; i++ {
		res = append(res, pool[i].tweetId)
	}
	return res
}

// Follow 关注一个博主
func (t *Twitter) Follow(followerId int, followeeId int) {
	if t.following[followerId] == nil {
		t.following[followerId] = map[int]bool{}
	}
	t.following[followerId][followeeId] = true
}

// Unfollow 取消关注
func (t *Twitter) Unfollow(followerId int, followeeId int) {
	if t.following[followerId] != nil {
		delete(t.following[followerId], followeeId)
	}
}
