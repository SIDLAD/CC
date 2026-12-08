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

#define double long double
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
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

int guessC = 0;

int guess(int a, int b) {
    guessC += 1;
    cout << a << " " << b << endl;
    string s;
    cin >> s;
    assert(s[0] != 'W');
    int x = stol(s);
    return x;
}

void solve(int a, int b, int d) {
    if(a - d > 0 and a + d != b - d and b + d <= mx) {
        int x = guess(a, b + 1);
        if(x == d) for(int i=1;i<=8;++i) guess(a - d, a + d);
        else for(int i=1;i<=8;++i) guess(b - d, b + d);
        return;
    }
    vi pts;
    auto inrange = [](auto x) {return 0 < x and x <= mx;};
    vi pts_ {a - d, a + d, b - d, b + d};
    for(auto p: pts_) if(inrange(p)) pts.push_back(p);
    sort(all(pts));
    pts.erase(unique(all(pts)), pts.end());
    
    if(sz(pts) <= 2) {
        if(sz(pts) == 1) pts.push_back(pts.back());
        for(int i=1;i<=9;++i) guess(pts[0], pts[1]);
        return;
    }
    assert(sz(pts) == 3);
    auto d1 = pts[1] - pts[0], d2 = pts[2] - pts[1];

    if(d1 < d2) {
        int p1 = pts[1] + pts[0] >> 1;
        int p2 = pts[2];
        auto x = guess(p1, p2);
        if(x != 0) for(int i=1;i<=8;++i) guess(pts[0], pts[1]);
        else for(int i=1;i<=8;++i) guess(pts[0], pts[2]);
    } else {
        int p1 = pts[1] + pts[2] >> 1;
        int p2 = pts[0];
        auto x = guess(p1, p2);
        if(x != 0) for(int i=1;i<=8;++i) guess(pts[1], pts[2]);
        else for(int i=1;i<=8;++i) guess(pts[1], pts[0]);
    }
}


signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    int T = 1;
    cin >> T;

    int a = 1399, b = 7133;
    
    for(int TT = 1; TT <= T; ++TT)
    {
        auto d = guess(a, b);
        solve(a, b, d);

        assert(guessC == 10);
        guessC = 0;
    }
}