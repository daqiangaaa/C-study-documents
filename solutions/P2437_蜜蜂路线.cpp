/*
 * 蜜蜂路线 —— 洛谷 P2437
 * ───────────────────────────────────────────────────────────────
 * 题意
 *   蜂房按 1..n 编号，蜜蜂只能从**编号小**的蜂房爬到**编号大**的相邻蜂房。
 *   从 m 号爬到 n 号（m < n）有多少条路线？
 *
 * 范围
 *   1 ≤ m < n ≤ 1000
 *   ⇒ 最多走 999 步 ⇒ fib(1000) 有 209 位 ⇒ **必须高精度**
 *
 * 思路
 *   ① 路线数只跟「要走几步」有关，跟起点编号无关 ⇒ 令 d = n-m。
 *   ② k 号蜂房的前驱只有 k-1 和 k-2 两个 ⇒ f[k] = f[k-1] + f[k-2]（斐波那契）。
 *   ③ 「一步都不走」也算 1 种路线 ⇒ f[0] = 1、f[1] = 1。
 *   ④ 答案超过 long long ⇒ vector<int> 存十进制，低位在前，逐位加。
 *
 * 为什么必须高精度
 *   long long 上限 9223372036854775807（19 位）
 *   fib(92) = 7540113804746346429  刚好装下
 *   fib(93) = 12200160415121876738 从这里开始溢出，而编译 -Wall -Wextra 一句警告都没有
 *
 * 当时踩的 2 个坑（原版在 ../_错题本/蜜蜂路线_斐波那契差一位_没开高精度.cpp）
 *   ① 漏了 f[0]=1 ⇒ f[i] 表示的是「走 i-1 步」，整个序列右移一格，样例 1 14 输出 233（应 377）
 *   ② 直接上 long long ⇒ 5 1000 输出负数
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> f[1005];            // f[i]：走 i 步的路线数，十进制，低位在前

vector<int> add(vector<int>& a, vector<int>& b) {
    int n = (int)max(a.size(), b.size());
    vector<int> c;
    int carry = 0;
    for (int i = 0; i < n || carry; i++) {   // 循环条件带 carry：最高位进 1 也自动补上
        int t = carry;
        if (i < (int)a.size()) t += a[i];
        if (i < (int)b.size()) t += b[i];
        c.push_back(t % 10);
        carry = t / 10;
    }
    if (c.empty()) c.push_back(0);
    return c;
}

int main() {
    int n, m;
    cin >> m >> n;
    n = n - m;                       // 剩下的就是要走的步数

    f[0] = vector<int>(1, 1);        // 0 步：原地不动，1 种 ← 原版漏掉的就是这一行
    f[1] = vector<int>(1, 1);        // 1 步：1 种
    for (int i = 2; i <= n; i++) {
        f[i] = add(f[i - 1], f[i - 2]);
    }

    for (int j = (int)f[n].size() - 1; j >= 0; j--) cout << f[n][j];
}
