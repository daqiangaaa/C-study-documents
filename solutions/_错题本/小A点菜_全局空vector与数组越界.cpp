#include <bits/stdc++.h>
using namespace std;
int n,m;
vector<int>v(n);
int f[1005];
int main(){
    cin>>n>>m;
    f[0]=1;
    for(int i=0;i<n;i++)
        cin>>v[i];
    int t=0;
    for(int i=0;i<n;i++){
        t+=v[i];
        for(int j=t;j>=v[i];j--){
            f[j]+=f[j-v[i]];
        }
    }
    cout<<f[m]<<'\n';
}