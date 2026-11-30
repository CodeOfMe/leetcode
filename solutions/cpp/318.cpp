// 318. Maximum Product of Word Lengths
#include "common.h"

class Solution {
public:
    int maxProduct(vector<string>& words) {
        // Each word is encoded as a 26-bit mask (bit k set if letter 'a'+k appears)
        vector<pair<int,int>> ws;   // (mask, len)
        for (const string& w : words) {
            int mask = 0;
            for (char c : w) mask |= 1 << (c - 'a');
            ws.push_back({mask, (int)w.size()});
        }
        // Sort words by length descending
        sort(ws.begin(), ws.end(), [](const pair<int,int>& a, const pair<int,int>& b) {
            return a.second > b.second;
        });

        int mx = 0;
        // Double loop over all possible word pairs
        for (int i = 0; i + 1 < (int)ws.size(); i++) {
            for (int j = i + 1; j < (int)ws.size(); j++) {
                int prod = ws[i].second * ws[j].second;
                // If the current product can't beat the best, break the inner loop
                if (prod <= mx) break;
                // If the two words share no common character, update the maximum product
                else if ((ws[i].first & ws[j].first) == 0) mx = prod;
            }
        }
        return mx;
    }
};
