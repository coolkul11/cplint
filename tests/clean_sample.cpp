#include <bits/stdc++.h>
using namespace std;

#define endl '\n'

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int arr[100];
    memset(arr, 0, sizeof(arr));
    memset(arr, -1, sizeof(arr));
    memset(arr, 0x3f, sizeof(arr));

    // Ignored: memset(arr, 1, sizeof(arr)); 1 << 40;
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
