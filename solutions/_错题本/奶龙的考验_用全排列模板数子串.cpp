#include <bits/stdc++.h>
using namespace std;
int n;
long long ans=0;
vector<int>v(100005);
bool used[555555];
void dfs(int cnt,int sum){
    if(cnt==n){
        return;
    }
    if(sum%26==0)ans++;
    for(int i=0;i<n;i++){
        if(used[i])continue;
        used[i]=1;
        v[cnt]=i;
        dfs(cnt+1,sum+v[cnt]);
        used[i]=0;
    }
}
int main(){
    string s;
    cin>>n>>s;
    for(int i=0;i<n;i++){
        v[i]=s[i]-'a';
    }
    dfs(0,0);
    cout<<ans<<'\n';
}