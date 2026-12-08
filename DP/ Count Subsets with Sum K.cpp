int findWays(vector<int>& arr, int k)
{
    const int MOD = 1e9 + 7;

    int n = arr.size();

    vector<vector<int>> dp(n, vector<int>(k + 1, 0));

    // Base Case
    if (arr[0] == 0)
        dp[0][0] = 2;   // {} and {0}
    else
        dp[0][0] = 1;   // only {}

    if (arr[0] != 0 && arr[0] <= k)
        dp[0][arr[0]] = 1;

    for (int ind = 1; ind < n; ind++)
    {
        for (int sum = 0; sum <= k; sum++)
        {
            int notTake = dp[ind - 1][sum];

            int take = 0;
            if (arr[ind] <= sum)
                take = dp[ind - 1][sum - arr[ind]];

            dp[ind][sum] = (take + notTake) % MOD;
        }
    }

    return dp[n - 1][k];
}