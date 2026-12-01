#include <bits/stdc++.h>
using namespace std;
int f[1005];
int main(){
    f[1]=1;
    int n;
    cin>>n;
    for(int i=2;i<=n;i++){
        int t=i;
        while(t/2){
            for(int j=t/2;j>=1;j--){
                f[i]+=f[j];
            }
            t/=2;
        }
    }
    cout<<f[n];
}