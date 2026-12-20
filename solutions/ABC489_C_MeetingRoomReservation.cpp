// AtCoder ABC489 C - Meeting Room Reservation
// N 个会议室，第 i 个已有一个预约区间 [L[i], R[i])。
// 有 Q 次询问，每次问区间 [S, E) 内全程空闲的会议室有多少个。
// 区间定义为 a <= t < b，左闭右开。
//
// 思路：一个会议室在全段 [S, E) 都空闲，当且仅当它的预约
// 完全在 S 之前结束（R <= S），或完全在 E 之后才开始（L >= E）。
// 把 L 和 R 分别排序，用二分统计：
//   1) R <= S 的个数：upper_bound(r, S)
//   2) L >= E 的个数：l.end() - lower_bound(l, E)
// 两类不会重叠（因为 L < R 且 S < E），直接相加即可。
//
// 复杂度：O((N + Q) log N)，N、Q <= 2*10^5。
// 注意：端点最大 10^9，用 int 存没问题，但计数用 long long 更稳；
// 不能按“区间与 [S,E) 不交”去逐条判断，那样每次询问 O(N) 会超时。

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;

    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) {
        cin >> l[i] >> r[i];
    }

    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    while (q--) {
        long long ans = 0;
        int a, b;
        cin >> a >> b;

        ans += upper_bound(r.begin(), r.end(), a) - r.begin();
        ans += l.end() - lower_bound(l.begin(), l.end(), b);

        cout << ans << '\n';
    }

    return 0;
}
