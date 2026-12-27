class Solution {
    int n;
    string s;
    vector<vector<int>> memo;
    const int INF = 1e9;
    int solve(int i, int state) {
        if (i == n) {
            // If the last index was an unfed hamster waiting for a bucket at n, invalid.
            return (state == 2) ? INF : 0;
        }
        int &res = memo[i][state];
        if (res != -1) return res;
        int ans = INF;
        if (s[i] == 'H') {
            if (state == 2) {
                // Previous hamster needed a bucket here, but 'H' cannot hold one.
                return res = INF;
            }
            // If state == 1, bucket at i-1 feeds this hamster; else it must be fed by i+1.
            int nextState = (state == 1) ? 0 : 2;
            ans = solve(i + 1, nextState);
        } else { // s[i] == '.'
            // Option 1: Place a bucket here (satisfies state == 2 and feeds i+1).
            ans = min(ans, 1 + solve(i + 1, 1));
            // Option 2: Leave it empty (only valid if i-1 wasn't waiting for a bucket).
            if (state != 2) {
                ans = min(ans, solve(i + 1, 0));
            }
        }
        return res = ans;
    }

public:
    int minimumBuckets(string hamsters) {
        n = hamsters.size();
        s = hamsters;
        memo.assign(n, vector<int>(3, -1));
        int ans = solve(0, 0);
        return ans >= INF ? -1 : ans;
    }
};
