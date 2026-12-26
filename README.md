# cplint

A small single-file C++17 linter I made for competitive programming. I kept losing points on silly bugs that `-Wall` stays quiet about (like calling `memset` with `1`, doing `v.size() - 1` on an empty vector, or forgetting fast I/O), so I put together a quick CLI tool to check a `.cpp` file before submitting. It uses simple regex checks after stripping comments and strings, so use it alongside `-Wall -Wextra` rather than instead of it.

## What it checks

- `no-endl` warns when `endl` shows up outside comments and strings, unless `#define endl '\n'` (or `"\n"`) is in the file.
- `no-fast-io` warns if `cin` or `cout` is used without both `sync_with_stdio(false)` (or `0`) and `cin.tie(nullptr)` (or `0` / `NULL`).
- `mixed-io` gives an error when `scanf`, `printf`, `getchar`, `putchar`, or `puts` is used in a file that also calls `sync_with_stdio(false)`.
- `memset-bad-val` gives an error if `memset` fills with anything other than `0`, `-1`, `0x3f`, `0x7f`, `0xc0`, `0xff`, or `false` (hex is case-insensitive).
- `signed-shift` gives an error for shifts like `1 << 31` or higher on a plain `1` literal (suggests `1LL << k`).
- `pow-float` warns on `pow(...)` calls because floating point precision can mess up large integer powers.
- `accumulate-int` warns when the third argument to `accumulate` is a plain integer literal like `0` with no `LL` or `U` suffix.
- `size-underflow` warns on `.size() - ...` unless there is an `(int)`, `(ll)`, or `(long long)` cast right before the variable name.

You can also put `// cplint-ignore` on any line to skip warnings or errors on that line (handy for `endl` in interactive problems).

## How to build and run locally

You only need a C++17 compiler like `g++` (or `clang++` with the same flags). `make` (`mingw32-make` on Windows) and Python 3 are optional if you want to run the Makefile and test script. There is no CMake setup since it is just one source file.

1. Clone the repo and go into the folder:

```sh
git clone https://github.com/coolkul11/cplint.git
cd cplint
```

2. Compile it with `g++` (on Windows you can output `cplint.exe` instead):

```sh
g++ -std=c++17 -O2 -Wall -Wextra cplint.cpp -o cplint
```

With `clang++`, the same flags work:

```sh
clang++ -std=c++17 -O2 -Wall -Wextra cplint.cpp -o cplint
```

Or use the Makefile (`mingw32-make` on Windows, `make` on Linux or macOS):

```sh
make
```

3. Run it on any `.cpp` file (use `.\cplint.exe` on Windows):

```sh
./cplint sol.cpp
./cplint --strict sol.cpp
```

By default it returns exit code `1` only on errors (and `0` if there are only warnings or nothing). With `--strict`, warnings also return `1`. To run the tests, run `python tests/run_tests.py ./cplint` (or `./cplint.exe` on Windows, or `mingw32-make test`).

## Example usage

Suppose `sol.cpp` looks like this:

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int dp[100];
    memset(dp, 1, sizeof(dp));

    vector<int> v = {1, 2, 3};
    long long s = accumulate(v.begin(), v.end(), 0);
    for (int i = 0; i < v.size() - 1; i++) {
        s += v[i];
    }

    cout << s << endl;
    return 0;
}
```

Running `.\cplint.exe sol.cpp` prints:

```text
sol.cpp:9: error: memset sets bytes, not ints (got 1) [memset-bad-val]
      memset(dp, 1, sizeof(dp));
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

- Flag 32-bit multiplication overflow on plain integer literals like `100000 * 100000`.
- Warn about `unordered_map` and `unordered_set` without a custom hash (to avoid anti-hash hacks on Codeforces).
- Swap the line-by-line regex checks for a small tokenizer so multi-line calls like `memset` or `accumulate` get checked too.

## License

This project is under the MIT License. See [LICENSE](LICENSE).
