//memoization method


int knapsack(int idx,int weight,vector<int>& values,vector<int>& weights,vector<vector<int>>&dp)
{
	if(idx==0)
	{
		if(weights[idx]<=weight) return values[0];
			return 0;
	}

	if(dp[idx][weight]!=-1) return dp[idx][weight];

	int not_take=0+knapsack(idx-1,weight,values,weights,dp);

	int take=0;

	if(weights[idx]<=weight)
	{
		take=values[idx]+knapsack(idx-1,weight-weights[idx],values,weights,dp);
	}

	return dp[idx][weight]=max(take,not_take);
}

int maxProfit(vector<int> &values, vector<int> &weights, int n, int w)
{
	vector<vector<int>>dp(n,vector<int>(w+1,-1));
	return knapsack(n-1,w,values,weights,dp);
}



//optimized solution for this 

int maxProfit(vector<int> &values, vector<int> &weights, int n, int w)
{
    vector<int> prev(w + 1, 0), curr(w + 1, 0);

    for(int wt = weights[0]; wt <= w; wt++)
        prev[wt] = values[0];

    for(int idx = 1; idx < n; idx++)
    {
        for(int wt = 1; wt <= w; wt++)
        {
            int nottake = prev[wt];

            int take = 0;
            if(weights[idx] <= wt)
            {
                take = values[idx] +
                       prev[wt - weights[idx]];
            }

            curr[wt] = max(take, nottake);
        }

        prev = curr;
    }

    return prev[w];
}