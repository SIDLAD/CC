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
    vector<int> p(n + 1, 1);
    vector<vi> ch(n + 1);
    for(int i=2;i<=n;++i) cin >> p[i], ch[p[i]].push_back(i);
    vector<vi> binLift(bit_width(unsigned(n - 1)), vi(n + 1));
    binLift[0] = p;
    for(int i=1;i<sz(binLift);++i) for(int j=1;j<=n;++j)
        binLift[i][j] = binLift[i-1][binLift[i-1][j]];
    
    vector<pii> inOut(n + 1);
    int timer = 0;
    auto dfs = [&](auto self, int cur) -> void{
        inOut[cur].first = timer++;
        for(auto c: ch[cur]) self(self, c);
        inOut[cur].second = timer++;
    }; dfs(dfs, 1);

    auto check = [&](int outer, int inner) -> bool {
        return  
        (inOut[outer].first <= inOut[inner].first and inOut[outer].second >= inOut[inner].second);
    };

    while(q--) {
        int a, b;
        cin >> a >> b;
        for(int i = sz(binLift) - 1; i >= 0; --i) {
            if(check(binLift[i][a], b));
            else a = binLift[i][a];
        }
        if(check(a, b)) cout << a << endl;
        else cout << p[a] << endl;
    }
}