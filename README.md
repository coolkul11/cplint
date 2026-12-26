# cplint

A small single-file C++17 linter I built for competitive programming. I kept getting bitten by simple bugs that `-Wall` doesn't complain about (like `memset` with `1`, `v.size() - 1` on an empty vector, or forgetting fast I/O), so I made a quick CLI tool to run before submitting. It uses regex checks after stripping comments and strings, so think of it as an extra sanity check next to `-Wall -Wextra`.

## What it checks

- `no-endl`: flags `endl` outside comments and strings, unless `#define endl '\n'` (or `"\n"`) is present.
- `no-fast-io`: triggers if `cin` or `cout` shows up without `sync_with_stdio(false)` (or `0`) and `cin.tie(nullptr)` (or `0` / `NULL`).
- `mixed-io` (error): using `scanf`, `printf`, `getchar`, `putchar`, or `puts` in the same file as `sync_with_stdio(false)`.
- `memset-bad-val` (error): any `memset` fill value other than `0`, `-1`, `0x3f`, `0x7f`, `0xc0`, `0xff`, or `false` (hex works in either case).
- `signed-shift` (error): shifting a plain `1` literal by 31 or more, like `1 << 35` (use `1LL << k`).
- `pow-float`: catches `pow(...)` calls since floating point math can lose precision on big integer powers.
- `accumulate-int`: third argument to `accumulate` is a plain integer literal like `0` without an `LL` or `U` suffix.
- `size-underflow`: flags `.size() - ...` when there is no `(int)`, `(ll)`, or `(long long)` cast right before the variable.

Putting `// cplint-ignore` on a line skips checks for that line (useful for `endl` in interactive problems).

## How to build and run locally

Prerequisites: a C++17 compiler (`g++` or `clang++`). `make` (`mingw32-make` on Windows) and Python 3 are optional if you want the Makefile and test script. On Windows, replace `./cplint` with `.\cplint.exe` in the commands below.

```sh
git clone https://github.com/coolkul11/cplint.git
cd cplint
g++ -std=c++17 -O2 -Wall -Wextra cplint.cpp -o cplint
./cplint sol.cpp
```

You can also compile with `clang++` using the same flags, or just run `make` (`mingw32-make` on Windows). Pass `--strict` if you want warnings to return exit code `1` as well (by default only errors return `1`). To run the tests:

```sh
python tests/run_tests.py ./cplint
```

## Example usage

With this `sol.cpp`:

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int arr[100];
    memset(arr, 1, sizeof(arr));

    vector<int> v = {1, 2, 3};
    long long s = accumulate(v.begin(), v.end(), 0);
    for (int i = 0; i < v.size() - 1; i++) {
        s += v[i];
    }

    cout << s << endl;
    return 0;
}
```

Running `.\cplint.exe sol.cpp` outputs:

```text
sol.cpp:9: error: memset sets bytes, not ints (got 1) [memset-bad-val]
      memset(arr, 1, sizeof(arr));
sol.cpp:12: warn: accumulate starts with 32-bit int; use 0LL [accumulate-int]
      long long s = accumulate(v.begin(), v.end(), 0);
sol.cpp:13: warn: .size() is unsigned; cast before subtracting [size-underflow]
      for (int i = 0; i < v.size() - 1; i++) {
sol.cpp:17: warn: use '\n' instead of endl [no-endl]
      cout << s << endl;
```

## Project structure

```text
cplint/
  cplint.cpp
  Makefile
  LICENSE
  README.md
  .gitignore
  tests/
    bad_sample.cpp
    clean_sample.cpp
    run_tests.py
```

## Things I plan to add later

- Catch 32-bit multiplication overflow on integer literals like `100000 * 100000`.
- Warn on `unordered_map` and `unordered_set` without a custom hash (anti-hash hacks on Codeforces).
- Move from line-by-line regexes to a tiny tokenizer so multi-line `memset` and `accumulate` calls are covered too.

## License

MIT License. See [LICENSE](LICENSE).
