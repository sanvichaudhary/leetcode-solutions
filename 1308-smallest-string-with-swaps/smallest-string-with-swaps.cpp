class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n), rank(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        function<int(int)> find = [&](int x) {
            if (parent[x] != x)
                parent[x] = find(parent[x]);
            return parent[x];
        };

        for (auto &p : pairs) {
            int a = find(p[0]);
            int b = find(p[1]);

            if (a != b) {
                if (rank[a] < rank[b])
                    swap(a, b);

                parent[b] = a;

                if (rank[a] == rank[b])
                    rank[a]++;
            }
        }

        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        for (auto &g : groups) {
            vector<int> indices = g.second;
            string chars;

            for (int idx : indices)
                chars += s[idx];

            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());

            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};