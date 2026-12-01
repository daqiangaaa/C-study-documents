#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    string s;
    cin>>n>>s;
    int pre = 0;
    long long ans = 0;
    int cnt[26] = {0};
    cnt[0] = 1;
    for (int i = 0; i < n; i++) {
        pre = (pre + (s[i] - 'a')) % 26;
        ans += cnt[pre];
        cnt[pre]++;
    }
    cout << ans << '\n';
}