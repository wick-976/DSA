#include <bits/stdc++.h>
using namespace std;
int main()
{
    vector<int>nums={2,3,1,1};
    int target=4;

    int n=nums.size();

    vector<vector<bool>>dp(n,vector<bool>(target+1,false));


    for(int i=0;i<n;i++)
        {
            dp[i][0]=true;
        }

    if(nums[0]<=target) dp[0][nums[0]]=true;

    for(int idx=1;idx<n;idx++)
        {
            for(int k=1;k<=target;k++)
                {
                    bool n_take=dp[idx-1][k];

                    bool take=false;

                    if(nums[idx]<=k)
                    {
                        take=dp[idx-1][k-nums[idx]];
                    }

                    dp[idx][k]=n_take || take;
                }
        }

    int sum=7;
    int mini=1e9;
    for(int i=0;i<=target;i++)
        {
            if(dp[n-1][i]==true)
            {
                mini=min(mini,abs((sum-i) - i));
            }
        }
    cout<<mini;
}