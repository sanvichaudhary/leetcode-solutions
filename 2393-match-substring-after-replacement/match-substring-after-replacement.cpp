class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> mp;

        for (auto &m : mappings) {
            mp[m[0]].insert(m[1]);
        }

        for (int i = 0; i <= s.size() - sub.size(); i++) {
            bool match = true;

            for (int j = 0; j < sub.size(); j++) {
                if (s[i + j] != sub[j] &&
                    !mp[sub[j]].count(s[i + j])) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};