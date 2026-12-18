class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        for (int r = 0; r < n; ++r) {
            for (int l = 0; l <= r; ++l) {
                long long subCost = prefNums[r + 1] * (prefCost[r + 1] - prefCost[l])
                                  + (long long)k * (prefCost[n] - prefCost[l]);
                dp[r + 1] = min(dp[r + 1], dp[l] + subCost);
            }
        }

        return dp[n];
    }
};