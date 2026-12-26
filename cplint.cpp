#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_set>
#include <vector>

// Strip comments and string/char contents so regex checks don't hit them.
static std::string clean_line(const std::string& line, bool& in_block_comment) {
    std::string out;
    bool in_str = false;
    char quote = 0;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        char next = (i + 1 < line.size()) ? line[i + 1] : '\0';

        if (in_block_comment) {
            if (c == '*' && next == '/') { in_block_comment = false; ++i; }
            continue;
        }
        if (in_str) {
            if (c == '\\' && i + 1 < line.size()) { ++i; continue; }
            if (c == quote) in_str = false;
            continue;
        }
        if (c == '/' && next == '/') break;
        if (c == '/' && next == '*') { in_block_comment = true; ++i; continue; }
        if (c == '"' || c == '\'') { in_str = true; quote = c; continue; }
        out.push_back(c);
    }
    return out;
}

static bool is_safe_memset(const std::string& val) {
    static const std::unordered_set<std::string> ok = {
        "0", "-1", "0x3f", "0x3F", "0x7f", "0x7F", "0xc0", "0xC0", "0xff", "0xFF", "false"
    };
    return ok.count(val) > 0;
}

static int lint_file(const std::string& path, bool strict) {
    std::ifstream in(path);
    if (!in) {
        std::cerr << "cplint: cannot open " << path << "\n";
        return 2;
    }

    std::vector<std::string> raw, code;
    std::vector<bool> skip;
    bool in_block = false, defines_endl = false;
    bool uses_cpp_io = false, has_sync = false, has_tie = false;
    int first_io_line = 0;

    static const std::regex re_cpp_io(R"(\b(cin|cout)\b)");
    static const std::regex re_sync(R"(sync_with_stdio\s*\(\s*(false|0)\s*\))");
    static const std::regex re_tie(R"(cin\.tie\s*\(\s*(nullptr|NULL|0)\s*\))");

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        raw.push_back(line);
        skip.push_back(line.find("cplint-ignore") != std::string::npos);

        // Skip preprocessor lines, except remember if endl is redefined to '\n'.
        size_t first = line.find_first_not_of(" \t");
        if (first != std::string::npos && line[first] == '#') {
            if (line.find("#define") == first && line.find("endl") != std::string::npos &&
                (line.find("'\\n'") != std::string::npos || line.find("\"\\n\"") != std::string::npos)) {
                defines_endl = true;
            }
            code.push_back("");
            continue;
        }

        std::string c = clean_line(line, in_block);
        code.push_back(c);

        if (!uses_cpp_io && std::regex_search(c, re_cpp_io)) {
            uses_cpp_io = true;
            first_io_line = static_cast<int>(code.size());
        }
        if (std::regex_search(c, re_sync)) has_sync = true;
        if (std::regex_search(c, re_tie)) has_tie = true;
    }

    static const std::regex re_endl(R"(\bendl\b)");
    static const std::regex re_cio(R"(\b(scanf|printf|getchar|putchar|puts)\s*\()");
    static const std::regex re_memset(R"(\bmemset\s*\([^,]+,\s*([^,\s)]+))");
    static const std::regex re_shift(R"(\b1\s*<<\s*(\d+))");
    static const std::regex re_pow(R"(\bpow\s*\()");
    static const std::regex re_accum(R"(\baccumulate\s*\([^,]+,[^,]+,\s*(\d+)\s*[,)])");
    static const std::regex re_size(R"((\((int|long long|ll)\)\s*)?[\w\[\]]+\.size\(\)\s*-)");

    int errors = 0, warnings = 0;
    auto report = [&](int ln, const char* rule, bool is_err, const std::string& msg) {
        if (skip[ln - 1]) return;
        if (is_err) ++errors; else ++warnings;
        std::cout << path << ':' << ln << ": " << (is_err ? "error" : "warn")
                  << ": " << msg << " [" << rule << "]\n  " << raw[ln - 1] << "\n";
    };

    for (size_t i = 0; i < code.size(); ++i) {
        const std::string& c = code[i];
        int ln = static_cast<int>(i + 1);
        std::smatch m;

        if (!defines_endl && std::regex_search(c, re_endl))
            report(ln, "no-endl", false, "use '\\n' instead of endl");
        if (has_sync && std::regex_search(c, m, re_cio))
            report(ln, "mixed-io", true, m[1].str() + " mixed with sync_with_stdio(false)");
        if (std::regex_search(c, m, re_memset) && !is_safe_memset(m[1].str()))
            report(ln, "memset-bad-val", true, "memset sets bytes, not ints (got " + m[1].str() + ")");
        if (std::regex_search(c, m, re_shift) && std::stoi(m[1].str()) >= 31)
            report(ln, "signed-shift", true, "1 << " + m[1].str() + " overflows 32-bit int; use 1LL << k");
        if (std::regex_search(c, re_pow))
            report(ln, "pow-float", false, "pow() uses floating-point; prefer integer binary exp");
        if (std::regex_search(c, m, re_accum))
            report(ln, "accumulate-int", false, "accumulate starts with 32-bit int; use 0LL");
        if (std::regex_search(c, m, re_size) && !m[1].matched)
            report(ln, "size-underflow", false, ".size() is unsigned; cast before subtracting");
    }

    if (uses_cpp_io && !(has_sync && has_tie)) {
        report(first_io_line, "no-fast-io", false,
               "cin/cout used without sync_with_stdio(false) and cin.tie(nullptr)");
    }

    return (errors > 0 || (strict && warnings > 0)) ? 1 : 0;
}

int main(int argc, char** argv) {
    bool strict = false;
    std::vector<std::string> files;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--strict") strict = true;
        else if (a == "-h" || a == "--help") {
            std::cout << "usage: cplint [--strict] <file.cpp ...>\n";
            return 0;
        } else files.push_back(a);
    }

    if (files.empty()) {
        std::cerr << "usage: cplint [--strict] <file.cpp ...>\n";
        return 2;
    }

    int exit_code = 0;
    for (const auto& f : files) exit_code = std::max(exit_code, lint_file(f, strict));
    return exit_code;
}
