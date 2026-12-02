//recurion we are using the top-down apporoach


bool solve(int ind, int target, vector<int>& arr)
{
    // Base cases
    if(target == 0)
        return true;

    if(ind == 0)
        return arr[0] == target;

    // Not Take
    bool notTake = solve(ind - 1, target, arr);

    // Take
    bool take = false;

    if(arr[ind] <= target)
    {
        take = solve(ind - 1, target - arr[ind], arr);
    }

    return take || notTake;
}

bool subsetSumToK(int n, int k, vector<int>& arr)
{
    return solve(n - 1, k, arr);
}



//now we are applying the memoization method to this 

bool solve(int ind, int target, vector<int>& arr,
           vector<vector<int>>& dp)
{
    if(target == 0)
        return true;

    if(ind == 0)
        return arr[0] == target;

    if(dp[ind][target] != -1)
        return dp[ind][target];

    bool notTake = solve(ind - 1, target, arr, dp);

    bool take = false;

    if(arr[ind] <= target)
    {
        take = solve(ind - 1, target - arr[ind], arr, dp);
    }

    return dp[ind][target] = take || notTake;
}

bool subsetSumToK(int n, int k, vector<int>& arr)
{
    vector<vector<int>> dp(n, vector<int>(k + 1, -1));

    return solve(n - 1, k, arr, dp);
}



//no we are using the tabultion method for this 
//we have to  declare a dp size of n*target+1



bool subsetSumToK(int n, int k, vector<int>& arr)
{
    vector<vector<bool>> dp(n, vector<bool>(k + 1, false));

    // Base case: target 0 is always possible
    for(int i = 0; i < n; i++)
    {
        dp[i][0] = true;
    }

    // First element can form its own value
    if(arr[0] <= k)
    {
        dp[0][arr[0]] = true;
    }

    // Build the DP table
    for(int ind = 1; ind < n; ind++)
    {
        for(int target = 1; target <= k; target++)
        {
            bool notTake = dp[ind - 1][target];

            bool take = false;

            if(arr[ind] <= target)
            {
                take = dp[ind - 1][target - arr[ind]];
            }

            dp[ind][target] = take || notTake;
        }
    }

    return dp[n - 1][k];
}



//now we are applying the space optimization
//where we use the curr and prev vector concept


bool subsetSumToK(int n, int k, vector<int>& arr)
{
    vector<bool> prev(k + 1, false);

    // Base case
    prev[0] = true;

    if(arr[0] <= k)
    {
        prev[arr[0]] = true;
    }

    for(int ind = 1; ind < n; ind++)
    {
        // Traverse backwards
        for(int target = k; target >= 0; target--)
        {
            bool notTake = prev[target];

            bool take = false;

            if(arr[ind] <= target)
            {
                take = prev[target - arr[ind]];
            }

            prev[target] = take || notTake;
        }
    }

    return prev[k];
}



//time complexity for the each 
/*Comparison of all four approaches
Approach	Time	Auxiliary space
Recursion	(O(2^n)) (O(n))
Memoization	(O(nk))	(O(nk)+O(n))
Tabulation	(O(nk))	(O(nk))
Space optimization	(O(nk))	(O(k))
