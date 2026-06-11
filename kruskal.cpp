#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>

using namespace std;

class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);

        for (int i = 1; i <= n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);

        if (pa == pb)
            return false;

        if (rank[pa] < rank[pb])
            swap(pa, pb);

        parent[pb] = pa;

        if (rank[pa] == rank[pb])
            rank[pa]++;

        return true;
    }
};

int main() {

    int n, m;
    cin >> n >> m;

    vector<tuple<int,int,int>> edges;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        edges.push_back(make_tuple(w, u, v));
    }

    sort(edges.begin(), edges.end());

    DSU dsu(n);

    int mstCost = 0;
    int edgesTaken = 0;

    for (auto edge : edges) {

        int w = get<0>(edge);
        int u = get<1>(edge);
        int v = get<2>(edge);

        if (dsu.unite(u, v)) {

            mstCost += w;
            edgesTaken++;

            if (edgesTaken == n - 1)
                break;
        }
    }

    cout << mstCost << endl;

    return 0;
}
