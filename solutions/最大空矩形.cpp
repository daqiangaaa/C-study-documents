#include <bits/stdc++.h>
using namespace std;
int a[1005][1005];
int main(){
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            cin>>a[i][j];
    int ans=0;
    int col[1005];
    for(int r1=1;r1<=n;r1++){
        for(int j=1;j<=m;j++) col[j]=1;
        for(int r2=r1;r2<=n;r2++){
            for(int j=1;j<=m;j++)
                if(a[r2][j]) col[j]=0;
            int cur=0;
            for(int j=1;j<=m;j++){
                if(col[j]){ cur++; ans=max(ans,cur*(r2-r1+1)); }
                else cur=0;
            }
        }
    }
    cout<<ans<<'\n';
}