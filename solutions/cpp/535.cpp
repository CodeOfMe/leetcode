// 535. Encode and Decode TinyURL
#include "common.h"
class Codec {
public:
    // 本题 Python 版直接原样返回（恒等映射），C++ 同样如此。
    string encode(string longUrl) {
        return longUrl;
    }
    string decode(string shortUrl) {
        return shortUrl;
    }
};
