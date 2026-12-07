// Graph.h - Graf berbobot tidak berarah: BFS, DFS, Dijkstra, Kruskal
#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include "Util.h"
using namespace std;

struct Edge {
    int tujuan;
    int bobot;
};

struct EdgeMST {
    int u, v, w;
};

//  Disjoint Set Union untuk Kruskal 
class DSU {
    vector<int> parent, rank_;
public:
    DSU(int n) : parent(n), rank_(n, 1) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false; // sudah terhubung -> akan membentuk siklus
        if (rank_[a] < rank_[b]) swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b]) rank_[a]++;
        return true;
    }
};

class Graph {
private:
    int V;
    vector<vector<Edge>> adj;

    void dfsRekursif(int u, vector<bool> &dikunjungi, vector<int> &urutan) {
        dikunjungi[u] = true;
        urutan.push_back(u);
        for (const Edge &e : adj[u])
            if (!dikunjungi[e.tujuan])
                dfsRekursif(e.tujuan, dikunjungi, urutan);
    }

public:
    Graph(int n) : V(n), adj(n) {}

    int jumlahTitik() { return V; }

    void tambahEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // tidak berarah
    }

    // Urutkan tetangga: yang terdekat (bobot terkecil) dikunjungi lebih dulu
    void urutkanTetangga() {
        for (int i = 0; i < V; i++)
            sort(adj[i].begin(), adj[i].end(), [](const Edge &a, const Edge &b) {
                if (a.bobot != b.bobot) return a.bobot < b.bobot;
                return a.tujuan < b.tujuan;
            });
    }

    void tampilkanAdjacency() {
        for (int i = 0; i < V; i++) {
            cout << "Titik " << i << " -> ";
            for (const Edge &e : adj[i])
                cout << "[" << e.tujuan << ", " << e.bobot << " km] ";
            cout << "\n";
        }
    }

    //  BFS (per tahap / level) 
    void bfs(int mulai) {
        vector<bool> dikunjungi(V, false);
        vector<int> level(V, -1);
        queue<int> q;
        vector<int> urutan;

        dikunjungi[mulai] = true;
        level[mulai] = 0;
        q.push(mulai);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            urutan.push_back(u);
            for (const Edge &e : adj[u]) {
                if (!dikunjungi[e.tujuan]) {
                    dikunjungi[e.tujuan] = true;
                    level[e.tujuan] = level[u] + 1;
                    q.push(e.tujuan);
                }
            }
        }

        cout << "Urutan kunjungan BFS: ";
        for (size_t i = 0; i < urutan.size(); i++)
            cout << urutan[i] << (i + 1 < urutan.size() ? " -> " : "\n");

        int maxLevel = 0;
        for (int l : level) maxLevel = max(maxLevel, l);
        cout << "\nPengelompokan per tahap:\n";
        for (int l = 0; l <= maxLevel; l++) {
            cout << "  Tahap " << l << ": ";
            for (int x : urutan) if (level[x] == l) cout << x << " ";
            cout << "\n";
        }
    }

    //  DFS (rekursif) 
    void dfs(int mulai) {
        vector<bool> dikunjungi(V, false);
        vector<int> urutan;
        dfsRekursif(mulai, dikunjungi, urutan);
        cout << "Urutan kunjungan DFS: ";
        for (size_t i = 0; i < urutan.size(); i++)
            cout << urutan[i] << (i + 1 < urutan.size() ? " -> " : "\n");
    }

    //  Dijkstra 
    // Mengisi dist dan prev (untuk merekonstruksi jalur)
    void dijkstra(int sumber, vector<int> &dist, vector<int> &prev) {
        dist.assign(V, INT_MAX);
        prev.assign(V, -1);
        typedef pair<int, int> iPair; // (jarak, titik)
        priority_queue<iPair, vector<iPair>, greater<iPair>> pq;

        dist[sumber] = 0;
        pq.push({0, sumber});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue; // data usang, lewati

            for (const Edge &e : adj[u]) {
                if (dist[u] + e.bobot < dist[e.tujuan]) {
                    dist[e.tujuan] = dist[u] + e.bobot;
                    prev[e.tujuan] = u;
                    pq.push({dist[e.tujuan], e.tujuan});
                }
            }
        }
    }

    // Susun jalur dari sumber ke tujuan menggunakan array prev
    vector<int> bangunJalur(int tujuan, const vector<int> &prev) {
        vector<int> jalur;
        for (int x = tujuan; x != -1; x = prev[x]) jalur.push_back(x);
        reverse(jalur.begin(), jalur.end());
        return jalur;
    }

    //  Kruskal (MST) 
    vector<EdgeMST> kruskal(int &totalJarak) {
        vector<EdgeMST> semua, hasil;
        for (int u = 0; u < V; u++)
            for (const Edge &e : adj[u])
                if (u < e.tujuan) semua.push_back({u, e.tujuan, e.bobot}); // hindari duplikat

        sort(semua.begin(), semua.end(), [](const EdgeMST &a, const EdgeMST &b) {
            return a.w < b.w;
        });

        DSU dsu(V);
        totalJarak = 0;
        for (const EdgeMST &e : semua) {
            if (dsu.unite(e.u, e.v)) {
                hasil.push_back(e);
                totalJarak += e.w;
                if ((int)hasil.size() == V - 1) break;
            }
        }
        return hasil;
    }
};

#endif