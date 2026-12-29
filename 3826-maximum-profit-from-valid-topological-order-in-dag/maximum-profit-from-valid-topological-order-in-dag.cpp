#include <vector>
#include <algorithm>
#include <bit>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereqMask(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereqMask[v] |= (1 << u);
        }

        int fullMask = (1 << n) - 1;
        const int NEG_INF = -1e9;
        vector<int> dp(1 << n, NEG_INF);
        dp[0] = 0;

        for (int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] == NEG_INF) continue;

            int pos = __builtin_popcount(static_cast<unsigned>(mask)) + 1;
            for (int v = 0; v < n; ++v) {
                if ((mask & (1 << v)) == 0 && (prereqMask[v] & mask) == prereqMask[v]) {
                    int nextMask = mask | (1 << v);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[v] * pos);
                }
            }
        }

        return dp[fullMask];
    }
};