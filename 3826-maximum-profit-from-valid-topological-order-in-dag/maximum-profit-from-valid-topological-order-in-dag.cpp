
class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);

        // Store prerequisites of every node
        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];
            pre[v] |= (1 << u);
        }

        int total = 1 << n;

        vector<long long> dp(total, -1);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount((unsigned)mask) + 1;

            for (int i = 0; i < n; i++) {

                // Skip already processed nodes
                if (mask & (1 << i)) continue;

                // All prerequisites must be processed
                if ((pre[i] & mask) != pre[i]) continue;

                int newMask = mask | (1 << i);

                long long profit =
                    dp[mask] + 1LL * score[i] * pos;

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[total - 1];
    }
};
