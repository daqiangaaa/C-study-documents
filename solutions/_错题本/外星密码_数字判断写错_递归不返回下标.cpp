#include <bits/stdc++.h>
using namespace std;
string s;
void solve(int k){
    int n=s[k]-'0'-1;
    int i=k+1;
    while(n--){
        if(s[i]=='['){
            solve(i+1);
        }
        else if(s[i]==']'){
            i=k+1;
        }
        else cout<<s[i];
    }
}
int main(){
    cin>>s;
    int n=(int)s.size();
    for(int i=0;i<n;i++){
        if(s[i]=='[')solve(i+1);
        else if(s[i]==']'||(s[i]<=9&&s[i]>=0))continue;
        else cout<<s[i];
    }
}
