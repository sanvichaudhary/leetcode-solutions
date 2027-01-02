class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        vector<vector<string>> ans;
        if (!dict.count(endWord)) return ans;
        unordered_map<string, vector<string>> parents;
        unordered_set<string> currentLevel{beginWord};
        bool found = false;

        while (!currentLevel.empty() && !found) {
        
            for (const string& w : currentLevel) {
                dict.erase(w);
            }

            unordered_set<string> nextLevel;

            for (const string& word : currentLevel) {
                string next = word;
                for (int i = 0; i < (int)next.size(); ++i) {
                    char orig = next[i];
                    for (char c = 'a'; c <= 'z'; ++c) {
                        if (c == orig) continue;
                        next[i] = c;
                        if (dict.count(next)) {
                            nextLevel.insert(next);
                            parents[next].push_back(word);
                            if (next == endWord) {
                                found = true;
                            }
                        }
                    }
                    next[i] = orig;
                }
            }

            currentLevel.swap(nextLevel);
        }

        if (!found) return ans;

        vector<string> path{endWord};
        dfs(endWord, beginWord, parents, path, ans);
        return ans;
    }

private:
    void dfs(const string& word,
             const string& beginWord,
             unordered_map<string, vector<string>>& parents,
             vector<string>& path,
             vector<vector<string>>& ans) {
        if (word == beginWord) {
            vector<string> seq = path;
            reverse(seq.begin(), seq.end());
            ans.push_back(move(seq));
            return;
        }

        auto it = parents.find(word);
        if (it == parents.end()) return;

        for (const string& p : it->second) {
            path.push_back(p);
            dfs(p, beginWord, parents, path, ans);
            path.pop_back();
        }
    }
};