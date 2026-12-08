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

void mergeSort(vi& v, int l, int r) {
    if(r - l <= 1) return;
    int mid = l + r >> 1;
    mergeSort(v, l, mid);
    mergeSort(v, mid, r);
    vi aux(r - l);
    int pl = l, pr = mid, p = 0;
    while(pl < mid and pr < r) {
        if(v[pl] <= v[pr])
            aux[p++] = v[pl++];
        else
            aux[p++] = v[pr++];
    }
    while(pl < mid) aux[p++] = v[pl++];
    while(pr < r) aux[p++] = v[pr++];
    for(int i=0; i+l < r; ++i) v[i + l] = aux[i];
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
        vi a(n);
        arrput(a);
        vi vals;
        for(int i=0;i+4<n;++i)
            vals.push_back(a[i] + a[i + 2] - a[i + 4]);
        mergeSort(vals, 0, sz(vals));
        int cur = 1, ans = 0;
        for(int i=1;i<sz(vals);++i) {
            if(vals[i] == vals[i-1])
                ans += cur ++;
            else cur = 1;
        }

        for(int i=0;i + 4 < n;++i) {
            if(i - 2 >= 0 and a[i-2] + a[i] - a[i + 2] == a[i] + a[i + 2] - a[i + 4])  
                ans--;
            if(i - 4 >= 0 and a[i-4] + a[i-2] - a[i] == a[i] + a[i+2] - a[i + 4])
                ans--;
        }

        cout << ans << endl;
    }
}