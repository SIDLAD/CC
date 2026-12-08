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

int n, q;
vi val;

struct segtree {
	int n;
	vi st;

	segtree() {} // for late init

	segtree(vi& v): n(sz(v)), st(2*n) {
		build(v);
	}

	void build(vi& v) {
		for(int i=0;i<n;++i) st[i + n] = v[i];
		for(int i=n;i --> 1;) st[i] = max(st[i << 1], st[i << 1 | 1]);
	}

	int query(int l, int r) {
		++r;
		int res = -INF;
		for(l += n, r += n; l < r; l >>= 1, r >>= 1) {
			if(l&1) res = max(res, st[l++]);
			if(r&1) res = max(res, st[--r]);
		}
		return res;
	}

	void modify(int i, int x) {
		for(st[i += n] = x; i >>= 1;)
			st[i] = max(st[i << 1], st[i << 1 | 1]);
	}
};

struct HLD {
	vi subtreeSz;
	vi hldRoot;
	vi pos;
	vi valOri;
	vi stValOri;
	vi par;
	vi depth;
	segtree st;
	vector<vi>& edges;
	HLD(vector<vi>& edges, vi val): edges(edges), valOri(val) {
		subtreeSz.resize(edges.size());
		hldRoot.resize(edges.size());
		pos.resize(edges.size());
		par.resize(edges.size());
		depth.resize(edges.size());
		dfsSz();
		dfsHld();
		debug(hldRoot);
		debug(stValOri);
		debug(pos);
		st = segtree(stValOri);
	}

	void dfsSz(int node = 1, int p = 0, int d = 0) {
		if(p)
			edges[node].erase(find(all(edges[node]), p)),
			par[node] = p;
		depth[node] = d ++;
		subtreeSz[node] = 1;
		for(auto& c: edges[node]) {
			dfsSz(c, node, d);
			subtreeSz[node] += subtreeSz[c];
			if(subtreeSz[c] > subtreeSz[edges[node][0]])
				swap(c, edges[node][0]);
		}
	}

	void dfsHld(int node = 1) {
		if(!hldRoot[node]) hldRoot[node] = node;
		pos[node] = sz(stValOri);
		stValOri.push_back(valOri[node]);
		for(auto c: edges[node]) {
			if(c == edges[node][0]) hldRoot[c] = hldRoot[node];
			dfsHld(c);
		}
	}

	int query(int a, int b) {
		int res = -INF;
		for(; hldRoot[a] != hldRoot[b]; b = par[hldRoot[b]]) {
			if(depth[hldRoot[a]] > depth[hldRoot[b]]) swap(a, b);
			res = max(res, st.query(pos[hldRoot[b]], pos[b]));
		}
		//they now have to lie on the same hldRoot;
		assert(hldRoot[a] == hldRoot[b]);
		if(depth[a] > depth[b]) swap(a, b);
		res = max(res, st.query(pos[a], pos[b]));
		return res;
	}

	void modify(int s, int x) {
		st.modify(pos[s], x);
	}
};

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);
	cout.precision(numeric_limits<double>::max_digits10);
	// freopen("input.txt","r",stdin);
	// freopen("output.txt","w",stdout);
	cin >> n >> q;
	val.assign(n + 1, 0);
	for(int i=1;i<=n;++i) cin >> val[i];
	vector<vi> edges(n + 1);
	for(int i=0;i < n - 1;++i) {
		int u,v;
		cin >> u >> v;
		edges[u].push_back(v);
		edges[v].push_back(u);
	}

	HLD hld(edges, val);

	while(q--) {
		int tp, s, x, a, b;
		cin >> tp;
		if(tp == 1) {
			cin >> s >> x;
			hld.modify(s, x);
		}
		else {
			cin >> a >> b;
			cout << hld.query(a,b) << " ";
		}
		debug();
	}
	cout << endl;
}

/*
1(2) - 2(4) - 4(3)
|      |
3(1)   5(3)
 */