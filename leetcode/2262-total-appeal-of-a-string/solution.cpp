class Solution {
public:
    long long appealSum(string s) {
        // these kind of questions can easily be interpreted when though in terms of index's contribution
        int n = s.size();
        vector<int> last(26, -1);
        long long total = 0;

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            total += (long long)(i - last[c]) * (n - i);
            last[c] = i;
        }

        return total;
    }
};
