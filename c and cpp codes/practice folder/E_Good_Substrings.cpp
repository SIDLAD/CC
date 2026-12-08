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
    int T = 1;
    cin >> T;
    
    for(int TT = 1; TT <= T; ++TT)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        map<char,vi> pos;
        for(int i=0;i<n;++i) pos[s[i]].push_back(i);
        pos['6'].push_back(n);
        vi v(n + 1);
        vi a(n + 2);
        for(int i=0;i<n;++i) {
            auto t1 = lower_bound(all(pos['2']), i);
            if(t1 == pos['2'].end()) continue;
            auto z = lower_bound(all(pos['0']), *t1);
            if(z == pos['0'].end()) continue;
            auto t2 = lower_bound(all(pos['2']), *z);
            if(t2 == pos['2'].end()) continue;
            auto f = lower_bound(all(pos['5']), *t2);
            if(f == pos['5'].end()) continue;
            int fi = *f;
            int si = *lower_bound(all(pos['6']), *t2);
            if(si < fi) continue;
            v[i] += (si - fi);
            a[fi + 1] -= 1;
            a[si + 1] += 1;
        }
        debug(a);
        debug(v);
        partial_sum(all(a), a.begin());
        debug(a);
        for(int i=0;i<n;++i) v[i] += a[i];
        debug(v);
        partial_sum(all(v), v.begin());
        debug(v);
        debug();
        for(int i=0;i<n;++i) {
            cout << (i + 1) * (n - i) - v[i] << " ";
        } cout << endl;
    }
}