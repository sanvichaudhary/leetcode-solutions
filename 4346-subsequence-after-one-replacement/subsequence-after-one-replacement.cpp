
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int no = 0, yes = 0;

        for (char c : t) {
            int newNo = no, newYes = yes;

            if (no < n && s[no] == c)
                newNo = no + 1;

            if (yes < n && s[yes] == c)
                newYes = max(newYes, yes + 1);

            if (no < n)
                newYes = max(newYes, no + 1);

            no = newNo;
            yes = newYes;
        }

        return max(no, yes) == n;
    }
};
