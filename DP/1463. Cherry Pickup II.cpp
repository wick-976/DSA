class Solution {
public:
     vector<vector<vector<int>>> dp;
    int solve(int i,int r1,int r2,int n,int m,vector<vector<int>>& grid)
    {
        if(r1<0 || r1>=m||r2<0||r2>=m) return -1e9;

        if(i==n-1)
        {
            if(r1==r2)
            {
                return grid[i][r1];
            }
            else
            {
                return grid[i][r1]+grid[i][r2];
            }

        }
        if(dp[i][r1][r2]!=-1) return dp[i][r1][r2];

        int maxi=-1e9;

        for(int dj1=-1;dj1<=1;dj1++)
        {
            for(int dj2=-1;dj2<=1;dj2++)
            {
                int ans;

                if(r1==r2)
                {
                    ans=grid[i][r1];
                }
                else
                {
                    ans=grid[i][r1]+grid[i][r2];
                }

                ans+=solve(i+1,r1+dj1,r2+dj2,n,m,grid);

                maxi=max(maxi,ans);
            }
        }

        return dp[i][r1][r2]=maxi;
    }
    int cherryPickup(vector<vector<int>>& grid) {

        int n=grid.size();
        int m=grid[0].size();
         dp.assign(n,vector<vector<int>>(m,vector<int>(m, -1)));
        
        return solve(0,0,m-1,n,m,grid);

      
    }
};