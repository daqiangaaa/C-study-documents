#include <bits/stdc++.h>
using namespace std;
int a[105][105];
int f[105][105];
int main(){
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            cin>>a[i][j];
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            if(a[i][j]){
                f[i][j]=min(f[i-1][j],f[i][j-1]);
                f[i][j]=min(f[i][j],f[i-1][j-1])+1;
            }
        }
    }
    int ans=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            ans=max(ans,f[i][j]);
    cout<<ans<<'\n';
}