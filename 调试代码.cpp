#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n + 1), indeg(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        indeg[a[i]]+=1;
    }

    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if(indeg[i]==0)
        q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        int v = a[u];
        indeg[v]--;
        if(indeg[v]==0)
        q.push(v);
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if(indeg[i]>0)ans++;
    }

    cout << ans << '\n';
    return 0;
}
