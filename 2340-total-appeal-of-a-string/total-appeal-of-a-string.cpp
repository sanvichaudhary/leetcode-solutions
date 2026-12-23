class Solution {
public:
    long long appealSum(string s) {
        long long total = 0;
        long long cur = 0;
        vector<int> prev(26, -1);
        
        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - 'a';
            cur += i - prev[c];
            prev[c] = i;
            total += cur;
        }
        
        return total;
    }
};