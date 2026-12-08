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


template <typename T = int, typename V = T>
struct segtree
{
    int n;
    vector<T> tree;
    vector<V> lazy;
    T zero = INF; // Change according to QUERY operation
    V lazy_zero = 0; // Change according to MODIFY operation

    segtree(int sz)
    {
        n = sz;
        tree.clear();
        lazy.clear();
        tree.resize(2 * sz - 1, zero);
        lazy.resize(2 * sz - 1, lazy_zero);
        build(vi(n));
    }

    // template <typename U>
    // segtree(vector<U> &v) : segtree(v.size())
    // {
        // build(v);
    // }

    T combine(T a, T b)
    {
        // Change according to QUERY operation
        return min(a, b);
    }

    template <typename U>
    void build(const vector<U> &v, int id = 0, int segl = 0, int segr = -1)
    {
        if (segr == -1)segr = n - 1;
        if (segl == segr)
        {
            tree[id] = v[segl];  // Change according to MODIFY operation
            return;
        }
        int mid = (segl + segr) / 2;
        build(v, id + 1, segl, mid);
        build(v, id + 2 * (mid - segl + 1), mid + 1, segr);
        tree[id] = combine(tree[id + 1], tree[id + 2 * (mid - segl + 1)]);
    }

    void propagate(int id, int segl, int segr)
    {
        if(lazy[id] == lazy_zero)return;
        if(segl != segr)
        {
            int mid = (segl + segr) / 2;
            array<int , 2> children= {id + 1, id + 2 * (mid - segl + 1)};
            for(auto child : children)
            {
                tree[child] += lazy[id];  // Change according to MODIFY operation
                lazy[child] += lazy[id];  // Change according to MODIFY operation
            }
        }
        lazy[id] = lazy_zero;
    }

    template <typename U>
    void modify(U val, int index_l, int index_r, int id = 0, int segl = 0, int segr = -1)
    {
        if (segr == -1)segr = n - 1;
        if (index_l > index_r || index_l > segr || segl > index_r)
        {
            return;
        }
        propagate(id, segl, segr);
        
        if (segl >= index_l && segr <= index_r)
        {
            tree[id] += val; // Change according to MODIFY operation
            lazy[id] += val; // Change according to MODIFY operation
            return;
        }
        int mid = (segl + segr) / 2;
        modify(val, index_l, index_r, id + 1, segl, mid);
        modify(val, index_l, index_r, id + 2 * (mid - segl + 1), mid + 1, segr);
        tree[id] = combine(tree[id + 1], tree[id + 2 * (mid - segl + 1)]);
    }
    template <typename U>
    auto modify(U val, int index) { return modify(val, index, index); }

    T query(int index_l, int index_r, int id = 0, int segl = 0, int segr = -1)
    {
        if (segr == -1)segr = n - 1;
        if (index_l > index_r || index_l > segr || segl > index_r)
        {
            return zero;
        }
        propagate(id, segl, segr);
        
        if (segl >= index_l && segr <= index_r)
        {
            return tree[id];
        }
        int mid = (segl + segr) / 2;
        T leftVal = query(index_l, index_r, id + 1, segl, mid);
        T rightVal = query(index_l, index_r, id + 2 * (mid - segl + 1), mid + 1, segr);
        return combine(leftVal, rightVal);
    }
    auto query(int index) { return query(index, index); }

    int walk(int index_l, int index_r, int id = 0, int segl = 0, int segr = -1) { // return index of last 0 between segl and segr, or n if doesn't exist
        if(segr == -1) segr += n;
        if (index_l > index_r || index_l > segr || segl > index_r) {
            return -1;
        }
        if(tree[id] != 0) return -1;
        if(segl == segr) return segl;
        propagate(id, segl, segr);

        int mid = (segl + segr) / 2;
        int rightVal = walk(index_l, index_r, id + 2 * (mid - segl + 1), mid + 1, segr);
        if(rightVal != -1) return rightVal;
        return walk(index_l, index_r, id + 1, segl, mid);
    }

    int walk(int index) {
        return walk(1, index);
    }
};


int n, m, q;
int a[(int)1e6 + 1];
int b[(int)1e6 + 1];
int type;
int i, x;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);
    cout.precision(numeric_limits<double>::max_digits10);
    // freopen("input.txt","r",stdin);
    // freopen("output.txt","w",stdout);
    int HI = (int)1e6 + 1;
    segtree st(HI);

    cin >> n >> m;
    multiset<int> unpicked;
    for(int i=1;i<=n;++i) cin >> a[i], unpicked.insert(a[i]);
    for(int i=1;i<=m;++i) cin >> b[i];

    for(int i=1;i<=m;++i) {
        if(auto it = unpicked.upper_bound(b[i]); it == unpicked.begin()) {
            st.modify(1, 1, b[i]);
        } else {
            --it;
            st.modify(1, *it + 1, b[i]);
            unpicked.erase(it);
        }
    }

    cin >> q;

    while(q--) {
        cin >> type >> i >> x;
        if(type == 1) {
            //remove i-th block
            auto xprev = a[i];
            auto it = unpicked.upper_bound(xprev);
            if(it == unpicked.begin()) {
                st.modify(1, 1, xprev);
            } else {
                --it;
                st.modify(1, *it + 1, xprev);
                unpicked.erase(it);
            }
            
            //add i-th block at pos x
            auto l = st.walk(x);
            if(l == -1) {
                st.modify(-1, 1, x);
            } else {
                st.modify(-1, l + 1, x);
                unpicked.insert(l);
            }

            a[i] = x;
        } else {
            // remove i-th laser
            auto xprev = b[i];
            auto l = st.walk(xprev);

            if(l == -1) st.modify(-1, 1, xprev);
            else {
                unpicked.insert(l);
                st.modify(-1, l + 1, xprev);
            }

            // add i-th laser to x
            auto it = unpicked.upper_bound(x);
            if(it == unpicked.begin()) {
                st.modify(1, 1, x);
            } else {
                --it;
                st.modify(1, *it + 1, x);
                unpicked.erase(it);
            }
            b[i] = x;
        }

        if(sz(unpicked)) {
            cout << *unpicked.rbegin() << endl;
        } else {
            cout << -1 << endl;
        }
    }
}