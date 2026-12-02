#include <bits/stdc++.h>
using namespace std;
int f[105][105];
int main(){
    int n=2,m=2;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            f[i][j]=min(f[i-1][j],f[i][j-1],f[i-1][j-1])+1;
    cout<<f[n][m];
}