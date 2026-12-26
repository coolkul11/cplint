#include <bits/stdc++.h>
using namespace std;

#define endl '\n'

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int dp[100];
    memset(dp, 0, sizeof(dp));
    memset(dp, -1, sizeof(dp));
    memset(dp, 0x3f, sizeof(dp));

    // Ignored: memset(dp, 1, sizeof(dp)); 1 << 40;
    string msg = "v.size() - 1 and pow(2, 10) inside a string";

    long long mask = 1LL << 40;
    vector<int> v = {1, 2, 3};
    long long sum = accumulate(v.begin(), v.end(), 0LL);

    for (int i = 0; i < (int)v.size() - 1; i++) {
        sum += i;
    }

    cout << mask + sum << endl;
    cout << msg.size() << '\n';
    return 0;
}
