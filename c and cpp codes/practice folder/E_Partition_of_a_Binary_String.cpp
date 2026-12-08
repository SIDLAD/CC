#include <bits/stdc++.h>
const long double EPS = 1e-10;
const long long int M = (long long int) 998'244'353;
using namespace std;
//insert policy here


#define MINT_MACRO

template<int _MOD = M>
struct Mint {
    static constexpr int MOD = _MOD;
    
    int val;
    Mint(long long v = 0) { if (v < 0) v = v % MOD + MOD; if (v >= MOD) v %= MOD; val = v; }
    Mint& operator=(long long v) { if (v < 0) v = v % MOD + MOD; if (v >= MOD) v %= MOD; val = v; return *this; }
    static int mod_inv(int a, int m = MOD) {
        int g = m, r = a, x = 0, y = 1, q;
        while (r != 0) q = g / r, g %= r, swap(g, r), x -= q * y, swap(x, y);
        return x < 0 ? x + m : x;
    } 
    explicit operator int() const { return val; }
    explicit operator bool() const { return val; }
    Mint& operator+=(const Mint &o) { val += o.val; if (val >= MOD) val -= MOD; return *this; }
    Mint& operator-=(const Mint &o) { val -= o.val; if (val < 0) val += MOD; return *this; }
    static unsigned fast_mod(uint64_t x, unsigned m = MOD) {
           #if !defined(_WIN32) || defined(_WIN64)
                return x % m;
           #endif
           unsigned x_high = x >> 32, x_low = (unsigned) x; unsigned quot, rem;
           asm("divl %4\n": "=a" (quot), "=d" (rem): "d" (x_high), "a" (x_low), "r" (m));
           return rem;
    }
    Mint& operator*=(const Mint &other) { val = fast_mod((uint64_t) val * other.val); return *this; }
    Mint& operator/=(const Mint &other) { return *this *= other.inv(); }
    friend Mint operator+(const Mint &a, const Mint &b) { return Mint(a) += b; }
    friend Mint operator-(const Mint &a, const Mint &b) { return Mint(a) -= b; }
    friend Mint operator*(const Mint &a, const Mint &b) { return Mint(a) *= b; }
    friend Mint operator/(const Mint &a, const Mint &b) { return Mint(a) /= b; }
    template<typename T>
    friend Mint operator+(const T& a, const Mint &b) { return Mint(a) += b; }
    template<typename T>
    friend Mint operator-(const T& a, const Mint &b) { return Mint(a) -= b; }
    template<typename T>
    friend Mint operator*(const T& a, const Mint &b) { return Mint(a) *= b; }
    template<typename T>
    friend Mint operator/(const T& a, const Mint &b) { return Mint(a) /= b; }
    Mint& operator++() { val=val==MOD-1?0:val+1; return *this; }
    Mint& operator--() { val=val==0?MOD-1:val-1; return *this; }
    Mint operator++(int32_t) { Mint before = *this; ++*this; return before; }
    Mint operator--(int32_t) { Mint before = *this; --*this; return before; }
    Mint operator-() const { return val == 0 ? 0 : MOD - val; }
    bool operator==(const Mint &other) const { return val == other.val; }
    bool operator!=(const Mint &other) const { return val != other.val; }
    Mint inv() const { return mod_inv(val); }
    Mint operator[](long long p) {
        assert(p >= 0);
        Mint a = *this, res = 1;
        while (p > 0) { if (p & 1) res *= a; a *= a, p >>= 1; }
        return res;
    }
    friend ostream& operator << (ostream &stream, const Mint &m) { return stream << m.val; }
    friend istream& operator >> (istream &stream, Mint &m) { long long v; stream >> v; m = v; return stream; }
};

using mint = Mint<>;

//insert randnum here

#if defined (ONLINE_JUDGE) || !__has_include (</home/sidlad/Desktop/Coding Folder/c and cpp codes/Debug.h>)
    void _exe() {}
    template <typename T, typename... V>
    const T& _exe(const T &t,const V&... v) {return t;}
    template <typename T, typename... V>
    T& _exe(T &t,V&... v) {return t;}
    #define debug(x...) (_exe(x))
    
    class CNothing {} cnothing;
    template <typename T>
    const CNothing& operator<<(const CNothing& proxy, const T&) {return proxy;}
    const CNothing& operator<<(const CNothing& proxy, std::ostream& (*)(std::ostream&)) {return proxy;}
    #define cerr cnothing
#else
    #include </home/sidlad/Desktop/Coding Folder/c and cpp codes/Debug.h>
#endif

#define int long long
#define double long double
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
#define endl '\n' //comment out for interactive problems
#define cout(x) cout << ((x) ? "YES" : "NO") << endl
#define rep(it, start, end) for (auto it = start; it != end; ++it)
#define arrput(var) for (auto &inVar : var) {cin >> inVar;}
#define arrprint(var) for (auto outVar : var) {cout << outVar << ' ';} cout << endl

const int INF =
#ifdef int
    LLONG_MAX/2
#else
    INT_MAX/2
#endif
;

template<typename T=int>
T input() {
    T x;
    cin >> x;
    return x;
}

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

mint stirling(int n, int m) {
    static mint st[5001][5001]{};
    if(st[1][1] == 0) {
        st[0][0] = st[1][1] = 1;
        for(int i=2;i<=5000;++i) for(int j=1;j<=i;++j)
            st[i][j] = st[i-1][j-1] + j * st[i-1][j];
    }
    assert(n >= 0 and m >= 0);

    return st[n][m];
}

mint bell(int n) {
    static mint b[5001];
    if(b[0] == 0) {
        for(int i=0;i<=5000;++i) for(int j=0;j<=i;++j)
            b[i] += stirling(i, j);
    }
    assert(n >= 0);
    return b[n];
}

mint factorial(int n) {
    static mint fact[5001];
    if(fact[0] == 0) 
    {
        fact[0] = 1;
        for(int i=1;i<=5000;++i) {
            fact[i] = fact[i - 1] * i;
        }
    }
    assert(n >= 0);
    return fact[n];
}

mint rfactorial(int n) {
    static mint rfact[5001];
    if(rfact[0] == 0) {
        rfact[5000] = factorial(5000).inv();
        for(int i=5000;i>=1;--i) {
            rfact[i - 1] = rfact[i] * i;
        }
    }

    assert(n >= 0);
    return rfact[n];
}

mint nck(int n, int k) {
    if(min(n,k) < 0 or k > n) return 0;
    return factorial(n) * rfactorial(k) * rfactorial(n - k);
}

mint bellv2(int n) {
    static mint b[5001];
    if(b[0] == 0) {
        b[0] = 1;
        for(int i=1;i<=5000;++i) {
            for(int j=0;j<i;++j) {
                b[i] += nck(i - 1, j) * b[i - 1 - j];
            }
        }
    }
    assert(n >= 0);
    return b[n];
}

mint blockM(int n) {
    static mint cache[5001] {};
    if(cache[2] == 0) {
        cache[2] = cache[3] = 1;
        for(int i=4;i<=5000;++i) {
            cache[i] = cache[i - 2] + cache[i - 3];
        }
    }
    assert(n >= 0);
    return cache[n];
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    int T = 1;
    cin >> T;
    
    for(int TT = 1; TT <= T; ++TT)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        int tot = n;
        mint ans = 1;
        int o = 0, z = 0;
        int run = 1, cur = s[0];
        for(int i=0;i<n;++i) {
            bool ch = false;
            if(i and s[i-1] != s[i]) ch = true;
            if(i < n - 1 and s[i] != s[i + 1]) ch = true;
            tot += ch;
            
            if(!ch) {
                if(s[i] == '0') o ++;
                else z ++;
            }

            if(i) {
                if(s[i] != cur) ++run;
                if(s[i] == cur or i == n - 1) {
                    if(run >= 2) ans *= blockM(run);
                    run = 1;
                }

                cur = s[i];
            }
        }

        cout << tot << " ";

        ans *= bellv2(o) * bellv2(z);

        cout << ans << endl;
    }
}