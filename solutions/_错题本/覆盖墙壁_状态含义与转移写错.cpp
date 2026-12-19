#include <bits/stdc++.h>
using namespace std;
int dp[1000005][4];
int main(){
    dp[0][0]=1;
    dp[1][0]=1;
    dp[1][1]=1;
    dp[1][2]=1;
    dp[1][3]=1;
    int n;
    cin>>n;
    for(int i=1;i<n;i++){
        dp[i][0]=dp[i-1][0];
        dp[i][1]=dp[i-1][0]+dp[i-1][2];
        dp[i][2]=dp[i-1][0]+dp[i-1][1];
        dp[i][3]=dp[i-1][0]*2+dp[i-1][1]+dp[i-1][2]+dp[i-1][3];
        }
    cout<<dp[n-1][3]<<'\n';
}
