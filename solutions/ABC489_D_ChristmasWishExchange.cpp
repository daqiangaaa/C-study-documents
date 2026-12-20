// AtCoder ABC489 D - Christmas Wish Exchange
// N 个人，第 i 个人想要礼物 a[i]（a[i] != i）。
// 每个人最终只能拿 a[i] 或自己的 i，所有礼物必须分给不同的人。
// 求最多有多少人拿到自己想要的礼物。
//
// 关键观察：拿到想要礼物的人的集合，必须对映射 i -> a[i] 封闭且一一对应，
// 所以最优方案就是让所有环上的人都拿到想要的礼物；其余树上的点只能放弃。
// 做法：把 i -> a[i] 看成有向图，用队列剥掉所有入度为 0 的点，
// 最后入度仍大于 0 的点都在环上，个数就是答案。
//
// 本题范围：N <= 2*10^5，时间 O(N)、空间 O(N)。
// 踩过的坑：读入时把 indeg[a[i]]++ 写成了 indeg[i]++，导致所有人入度都是 1，
// 队列为空，答案直接变成 N。

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n + 1), indeg(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        indeg[a[i]] += 1;
    }

    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0)
            q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        int v = a[u];
        indeg[v]--;
        if (indeg[v] == 0)
            q.push(v);
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] > 0)
            ans++;
    }

    cout << ans << '\n';
    return 0;
}
