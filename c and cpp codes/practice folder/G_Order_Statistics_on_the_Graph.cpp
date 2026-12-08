#include <bits/stdc++.h>
const long double EPS = 1e-10;
const long long int M = (long long int) 1e9 + 7;//998'244'353;
using namespace std;
//insert policy here

//insert mintcode here

//insert randnum here

#define DEBUG_HEADER "/home/sidlad/Desktop/Coding Folder/c and cpp codes/Debug.h"
#if defined (ONLINE_JUDGE) || !__has_include (DEBUG_HEADER)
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
    #include DEBUG_HEADER
    #include <sys/resource.h>
    struct _RunReport {
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        ~_RunReport() {
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
            rusage r; getrusage(RUSAGE_SELF, &r);
            std::cerr << "time: " << ms << " ms, mem: " << r.ru_maxrss / 1024 << " MB" << std::endl;
        }
    } _runReport;
#endif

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

constexpr int MAXN = 20;
int n, m, q;
int k[MAXN + 1];

ll t, a[MAXN + 1];
unsigned bitmaskE[MAXN + 1] {};
unsigned nextN[60 + 1][1 << MAXN + 1] {};

int f[MAXN + 1];

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    cin >> n >> m >> q;
    rep(i, 1, n + 1) cin >> k[i];
    while(m--){
        int u = input(), v = input();
        bitmaskE[v] |= 1 << u;
    }

    for(int i=0;i < 1 << MAXN + 1; i += 0b10) {
        for(int x=1;x<=n;x++) {
            if(__builtin_popcount(bitmaskE[x]) - __builtin_popcount(bitmaskE[x] & i) < k[x])
                nextN[0][i] |= 1 << x;
        }
    }
    for(int i=1;i<=60;++i) for(int x=0;x< 1 << MAXN + 1; x += 0b10) nextN[i][x] = nextN[i-1][nextN[i-1][x]];

    while(q--) {
        cin >> t;
        for(int i=1;i<=n;++i) cin >> a[i];
        vi vals(a + 1, a + 1 + n);
        debug(vals);
        sort(all(vals));
        vals.erase(unique(all(vals)), vals.end());

        vi initM(sz(vals));

        rep(i, 0, sz(vals)) {
            auto val = vals[i];
            for(int j=1;j<=n;++j) if(a[j] >= val) initM[i] |= 1 << j;
        }

        for(int b=0;b<=60;++b) if(t >> b & 1) for(auto& initM_ : initM) initM_ = nextN[b][initM_];
        for(int j=1;j<=n;++j) for(int i=0;i < sz(vals); ++i)
            if(auto initM_ = initM[i]; initM_ >> j & 1) f[j] = vals[i];

        for(int i=1;i<=n;++i) cout << f[i] << " ";
        cout << endl;
    }
}