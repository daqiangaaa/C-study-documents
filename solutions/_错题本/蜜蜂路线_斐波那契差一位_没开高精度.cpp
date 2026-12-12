#include <bits/stdc++.h>
using namespace std;
long long f[1005];
int main(){
    int n,m;
    cin>>m>>n;
    n=n-m;
    f[1]=1;
    f[2]=1;
    for(int i=3;i<=n;i++){
        f[i]=f[i-1]+f[i-2];
    }
    cout<<f[n]<<'\n';
}
