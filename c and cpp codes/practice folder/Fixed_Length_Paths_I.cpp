#include <bits/stdc++.h>
const long double EPS = 1e-10;
const long long int M = (long long int) 1e9 + 7;//998'244'353;
using namespace std;

#define POLICY_MACRO
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

template<typename... T>
using umap = gp_hash_table<T...,custom_hash>;  //use for integral datatypes
template<typename T>
using uset = gp_hash_table<T,null_type,custom_hash>;  //use for integral datatypes

template<typename T>
using ordered_set =  tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>; // order_of_key, find_by_order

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

struct CD {
    vector<vector<int>>& edges;
    vector<int> subsz;
    vector<bool> removed;
    vector<int> allLengths;
    int n;
    int sum = 0;
    int k;
    int mxD;

    CD(vector<vi>& edges, int k): k(k), edges(edges), n(sz(edges) - 1) {
        subsz.resize(n + 1);
        removed.resize(n + 1);
        allLengths.resize(k + 1);
        decompose();
    }

    void decompose(int root = 1) {
        int tot = dfsSz(root);
        int centroid = getCentroid(root, tot);
        removed[centroid] = true;
        allLengths[0] = 1;
        mxD = 0;
        for(auto nbr: edges[centroid]) if(!removed[nbr]) {
            getDistance1(nbr, allLengths);
            getDistance2(nbr, allLengths);
        }
        fill(allLengths.begin(), allLengths.begin() + mxD + 1, 0);
        for(auto nbr: edges[centroid]) if(!removed[nbr]) decompose(nbr);
    }

    int dfsSz(int node, int p=-1) {
        subsz[node] = 1;
        for(auto nbr: edges[node]) if(nbr != p and !removed[nbr])
            subsz[node] += dfsSz(nbr, node);
        return subsz[node];
    }

    int getCentroid(int node, int tot, int p=-1) {
        for(auto nbr: edges[node]) if(nbr != p and !removed[nbr])
            if(subsz[nbr] * 2 > tot) return getCentroid(nbr, tot, node);
        return node;
    }

    void getDistance1(int node,vector<int>& lengths, int d=1, int p=-1) {
        if(d > k) return;
        sum += lengths[k - d];
        d++;
        for(auto nbr: edges[node]) if(nbr != p and !removed[nbr])
            getDistance1(nbr, lengths, d, node);
    }
    void getDistance2(int node,vector<int>& lengths, int d=1, int p=-1) {
        if(d > k) return;
        lengths[d]++;
        mxD = max(mxD, d);
        d++;
        for(auto nbr: edges[node]) if(nbr != p and !removed[nbr])
            getDistance2(nbr, lengths, d, node);
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    
    int n, k;
    cin >> n >> k;
    vector<vector<int>> edges(n + 1);
    for(int i=0;i<n-1;++i) {
        int a, b;
        cin >> a >> b;
        edges[a].push_back(b);
        edges[b].push_back(a);
    }
    CD cd(edges, k);
    cout << cd.sum << endl;
}