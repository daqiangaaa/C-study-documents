#include <bits/stdc++.h>
using namespace std;
int a[1005][1005];
int f[1005][1005];
int main(){
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
        for(int j=0;j<=i;j++)
            cin>>a[i][j];
    for(int j=0;j<n;j++)f[n-1][j]=a[n-1][j];
    for(int i=n-2;i>=0;i--){
        for(int j=0;j<=i;j++){
            f[i][j]=a[i][j]+max(f[i+1][j],f[i+1][j+1]);
        }
    }
    cout<<f[0][0];
}
