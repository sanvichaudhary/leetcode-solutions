class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        vector<int> temp;

        function<void(int)> solve = [&](int idx) {
            ans.push_back(temp);

            for (int i = idx; i < nums.size(); i++) {
                if (i > idx && nums[i] == nums[i - 1])
                    continue;

                temp.push_back(nums[i]);
                solve(i + 1);
                temp.pop_back();
            }
        };

        solve(0);
        return ans;
    }
};