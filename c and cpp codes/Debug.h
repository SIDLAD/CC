#pragma once

//For debugging purposes
#include <bits/stdc++.h>
#define DEBUG_MACRO
using namespace std;

namespace debug_detail {
struct RunReport {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

    ~RunReport() {
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start).count();
        std::ifstream status("/proc/self/status");
        std::string line;
        std::cerr << "time: " << ms << " ms, mem: ";
        while (std::getline(status, line)) {
            if (!line.starts_with("VmHWM:")) continue;
            long long kib;
            if (std::istringstream(line.substr(6)) >> kib) {
                std::cerr << kib / 1024.0 << " MiB" << std::endl;
                return;
            }
            break;
        }
        std::cerr << "N/A" << std::endl;
    }
};

inline RunReport runReport;
} // namespace debug_detail

#ifdef MINT_MACRO
template<int _MOD>
void __print(Mint<_MOD> x) {cerr << x;}
#endif
#ifdef MINT_MACRO_RUNTIME_MOD
void __print(Mint x) {cerr << x;}
#endif
void __print(int x) {cerr << x;}
void __print(long x) {cerr << x;}
void __print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "1" : "0");}

template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (const auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(const T &t,const V&... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}
template <typename T, typename... V>
const T& _dbg(const char *s, const T &t, const V&... v) {cerr << "[" << s << "] = ["; _print(t,v...);return t;}
template <typename T, typename... V>
T& _dbg(const char *s, T &t, V&... v) {cerr << "[" << s << "] = ["; _print(t,v...);return t;}
void _dbg(const char *s) {cerr << "\n";};

#define debug(...) (_dbg(#__VA_ARGS__ __VA_OPT__(,) __VA_ARGS__))