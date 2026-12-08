#include<bits/stdc++.h>
using namespace std;

#define int long long

struct CD {
    vector<vector<pair<int,int>>> ancestors;
    vector<vector<int>>& edges;
    vector<int> minDist;
    vector<int> subtreeSz;
    vector<bool> isRemoved;
    int n;

    CD(vector<vector<int>>& edges): edges(edges), n((int)(edges.size()) - 1) {
        ancestors.resize(n + 1), minDist.resize(n + 1, LONG_LONG_MAX >> 2);
        isRemoved.resize(n + 1), subtreeSz.resize(n + 1);
        decompose();
    }

    void decompose(int root = 1) {
        int tot = dfsSz(root);
        int centroid = getCentroid(root, tot);
        isRemoved[centroid] = true;
        setDistance(centroid, centroid);
        for(auto nbr: edges[centroid]) if(!isRemoved[nbr]) decompose(nbr);
    }

    int dfsSz(int node, int p=-1) {
        subtreeSz[node] = 1;
        for(auto nbr: edges[node]) if(nbr != p and !isRemoved[nbr]) {
            subtreeSz[node] += dfsSz(nbr, node);
        }
        return subtreeSz[node];
    }

    int getCentroid(int node, int tot, int p=-1) {
        for(auto nbr: edges[node]) if(nbr != p and !isRemoved[nbr])
            if(subtreeSz[nbr] * 2 > tot) return getCentroid(nbr, tot, node);
        return node;
    }

    void setDistance(int cur, int from, int curDist=0, int p=-1) {
        ancestors[cur].emplace_back(from, curDist);
        for(auto nbr: edges[cur]) if(nbr != p and !isRemoved[nbr])
            setDistance(nbr, from, curDist + 1, cur);
    }

    void set(int node) {
        for(auto [anc, dist]: ancestors[node]) {
            minDist[anc] = min(minDist[anc], dist);
        }
    }

    int query(int node) {
        int mn = LONG_LONG_MAX >> 2;
        for(auto [anc, dist]: ancestors[node]) mn = min(mn, dist + minDist[anc]);
        return mn;
    }
};

signed main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> edges(n + 1);
    
    for(int i=1;i<n;++i) {
        int a, b;
        cin >> a >> b;
        edges[a].push_back(b);
        edges[b].push_back(a);
    }
    CD cd(edges);
    
    cd.set(1);
    while(m--) {
        int t, v;
        cin >> t >> v;

        if(t == 1) {
            cd.set(v);
        } else {
            cout << cd.query(v) << endl;
        }
    }

}