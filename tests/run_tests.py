import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BIN = sys.argv[1] if len(sys.argv) > 1 else str(ROOT / "cplint")


def run_on_code(code, *args):
    with tempfile.NamedTemporaryFile("wb", suffix=".cpp", delete=False) as f:
        f.write(code.encode("utf-8"))
        tmp = Path(f.name)
    try:
        return subprocess.run([BIN, *args, str(tmp)], text=True, capture_output=True)
    finally:
        tmp.unlink(missing_ok=True)


def rules_in(output):
    return set(re.findall(r"\[([a-z-]+)\]\s*$", output, flags=re.MULTILINE))


def check(name, cond, detail=""):
    if not cond:
        print(f"FAIL: {name}\n{detail}")
        sys.exit(1)
    print(f"ok: {name}")


def main():
    r = subprocess.run([BIN, str(ROOT / "tests" / "bad_sample.cpp")], text=True, capture_output=True)
    expected = {
        "memset-bad-val",
        "mixed-io",
        "signed-shift",
        "pow-float",
        "accumulate-int",
        "size-underflow",
        "no-endl",
    }
    check("bad_sample exit 1", r.returncode == 1, r.stdout + r.stderr)
    check("bad_sample rules", expected == rules_in(r.stdout), r.stdout)

    r = subprocess.run([BIN, "--strict", str(ROOT / "tests" / "clean_sample.cpp")], text=True, capture_output=True)
    check("clean_sample clean", r.returncode == 0 and r.stdout == "", r.stdout + r.stderr)

    fast_io_code = "int main() { int x; std::cin >> x; std::cout << x << '\\n'; }\n"
    r = run_on_code(fast_io_code)
    check("no-fast-io warn exit 0", r.returncode == 0 and rules_in(r.stdout) == {"no-fast-io"}, r.stdout)
    r = run_on_code(fast_io_code, "--strict")
    check("--strict warn exit 1", r.returncode == 1, r.stdout)

    ignore_code = (
        "int main() {\n"
        "    std::ios::sync_with_stdio(false);\n"
        "    std::cin.tie(nullptr);\n"
        "    std::cout << 1 << std::endl; // cplint-ignore\n"
        "}\n"
    )
    r = run_on_code(ignore_code, "--strict")
    check("cplint-ignore skips line", r.returncode == 0 and r.stdout == "", r.stdout)

    shift_code = "int main() { auto a = 1 << 35; auto b = 1LL << 40; }\n"
    r = run_on_code(shift_code)
    check("1<<35 flagged, 1LL<<40 ok", rules_in(r.stdout) == {"signed-shift"}, r.stdout)

    crlf_code = "int main() {\r\n    int a = 1 << 35;\r\n}\r\n"
    r = run_on_code(crlf_code)
    check("CRLF line number", ":2:" in r.stdout and "signed-shift" in r.stdout, r.stdout)

    print("all tests passed")


if __name__ == "__main__":
    main()
