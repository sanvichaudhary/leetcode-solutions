// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;
            if (isBadVersion(mid)) {
                right = mid;       // mid might be the first bad version
            } else {
                left = mid + 1;    // everything up to mid is good
            }
        }

        return left;
    }
};