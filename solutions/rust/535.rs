// 535. Encode and Decode TinyURL
// 本题 Python 版直接原样返回（恒等映射），Rust 同样如此。
struct Codec;

impl Codec {
    fn new() -> Self {
        Codec
    }

    fn encode(&self, long_url: String) -> String {
        long_url
    }

    fn decode(&self, short_url: String) -> String {
        short_url
    }
}
