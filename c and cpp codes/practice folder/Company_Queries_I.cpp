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

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    int n, q;
    cin >> n >> q;
    vector<int> p(n + 1);
    vector<int> depth(n + 1);
    vector<vi> c(n + 1);
    for(int i=2;i<=n;++i) {
        int par = input();
        p[i] = par;
        c[par].push_back(i);
    }

    auto dfsD = [&](auto self, int x) -> void {
        if(!p[x]) depth[x] = 1;
        else depth[x] = depth[p[x]] + 1;
        for(auto child: c[x]) self(self, child); 
    }; dfsD(dfsD, 1);

    vector<vi> binLift(bit_width(unsigned(n)),vi(n + 1));
    binLift[0] = p;
    for(int i=1;i<binLift.size();++i) for(int j=1;j<=n;++j)
        binLift[i][j] = binLift[i-1][binLift[i-1][j]];
    

    debug(binLift);
    while(q--) {
        int x, k;
        cin >> x >> k;
        for(int bit=bit_width(unsigned(n)); bit --> 0;) if(k >> bit & 1) {
            x = binLift[bit][x];
        }
        if(x) cout << x << endl;
        else cout << -1 << endl;
    }
}