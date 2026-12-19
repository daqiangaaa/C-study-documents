/*
 * Secret Cow Code —— 洛谷 P3612 [USACO17JAN]
 * ───────────────────────────────────────────────────────────────
 * 题意
 *   初始串是 "COW"。每一轮把当前串自己接在后面，再把新串的最后一位
 *   挪到最前面，得到更长的串。问无限生成的串里第 N 个字符是什么。
 *
 * 范围
 *   N 最大到 10^18 ⇒ 长度 len 和位置 pos 都必须用 long long。
 *
 * 思路：先把长度倍增加到覆盖 N，再折半往回定位
 *   1. len 从 s.size() 开始不断乘 2，直到 len >= N。
 *   2. 从这一轮开始，每次把 len 对半缩：
 *      - pos 落在左半段（pos <= len/2）：它在原串里，位置不变。
 *      - pos 落在右半段：右半段是原串整体向右挪了一位，
 *        所以 pos 对应原串的 pos - len/2 - 1；
 *        其中右半段第 1 个字符来自原串最后一位，对应 len/2。
 *   3. 缩到 len == s.size() 时，pos 就是初始串里的 1 基下标。
 *
 * 自测
 *   COW 8 → C
 *   COW 4 → W
 *   COW 3 → W
 */
#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    long long n;
    cin >> n;
    long long len = (int)s.size();
    while (len < n) {
        len *= 2;
    }
    long long pos = n;
    while (len > (int)s.size()) {
        long long p;
        if (pos <= len / 2) { p = pos; }
        if (pos > len / 2) {
            p = pos - len / 2;
            if (p == 1) pos = len / 2;
            else pos = p - 1;
        }
        len /= 2;
    }
    cout << s[pos - 1] << '\n';
    return 0;
}
