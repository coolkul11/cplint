#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int arr[100];
    memset(arr, 1, sizeof(arr));

    int n = 10;
    printf("%d\n", n);

    long long x = 1 << 35;
    long long z = pow(2, 10);

    vector<int> v = {1, 2, 3};
    long long sum = accumulate(v.begin(), v.end(), 0);
    for (int i = 0; i < v.size() - 1; i++) {
        sum += i;
    }

    cout << x + z + sum << endl;
    return 0;
}
