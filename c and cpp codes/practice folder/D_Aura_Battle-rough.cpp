#include <bits/stdc++.h>

const long double EPS = 1e-10;
const long long int M = (long long int) 1e9 + 7;//998'244'353;
using namespace std;
//insert policy here

//insert mintcode here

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
// #define endl '\n' //comment out for interactive problems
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

int mn = 1;
int mx = 10000;

auto gen = []() {
    vi v;
    for(int i=0;i*50 <= mx;++i) v.push_back(50*i);
    return v;
};

auto smallGen = [](int x) {
    vi v;
    for(int pt=max(1ll, x - 100); pt <= min(x + 100, mx); ++pt) v.push_back(pt);
    return v;
};

int getD(int a, int b, int u) {
    return min(abs(u - a), abs(u - b));
}

int solve(int a, int b, int d) {
    if(a - d > 0 and a + d != b - d and b + d <= mx) return 2 * d + 1;
    vi pts;
    auto inrange = [](auto x) {return 0 < x and x <= mx;};
    vi pts_ {a - d, a + d, b - d, b + d};
    for(auto p: pts_) if(inrange(p)) pts.push_back(p);
    sort(all(pts));
    pts.erase(unique(all(pts)), pts.end());
    
    if(sz(pts) <= 2) return d;
    assert(sz(pts) != 4);
    auto d1 = pts[1] - pts[0], d2 = pts[2] - pts[1];
    return d + (min(d1, d2) + 1) / 2;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);

    auto start = chrono::steady_clock::now();

    int goodX, goodY, goodAns = 10 * mx;
    
    for(auto x: gen()) for(auto y: gen()) if(x < y) {
        int ans =  0, mxpt = -1;
        for(int pt=1;pt<=mx;++pt) {
            auto ret = solve(x, y, getD(x, y, pt));
            if(ret > ans) mxpt = pt, ans = ret;
        }

        // int ans = 0, mxpt = -1;
        // for(auto pt: smallGen(mxpt_)) {
        //     auto ret = solve(x, y, getD(x, y, pt));
        //     if(ret > ans) mxpt = pt, ans = ret;
        // }

        if(ans < goodAns) goodAns = ans, goodX = x, goodY = y;
    }

    int perX, perY, perPt, perAns = 10 * mx;

    for(auto x: smallGen(goodX)) for(auto y: smallGen(goodY)) if(x < y) {
        int ans =  0, mxpt = -1;
        for(int pt=1;pt<=mx;++pt) {
            auto ret = solve(x, y, getD(x, y, pt));
            if(ret > ans) mxpt = pt, ans = ret;
        }

        if(ans < perAns) perAns = ans, perX = x, perY = y, perPt = mxpt;
    }

    debug(perX, perY, perAns);
    debug(solve(perX, perY, getD(perX, perY, perPt)));
    auto end = chrono::steady_clock::now();
    debug(chrono::duration_cast<chrono::milliseconds>(end - start).count());
}

// [perX, perY, perAns] = [1448, 7149, 2852]