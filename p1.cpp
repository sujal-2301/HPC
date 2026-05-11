#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

const int N = 7;
vector<vector<int>> adj(N);

void parallelBFS(int src) {
    vector<int> cur{src};
    vector<int> vis(N, 0);
    vis[src] = 1;

    cout << "Parallel BFS: ";

    while (!cur.empty()) {
        for (int x : cur) cout << x << " ";

        vector<int> next;
        #pragma omp parallel
        {
            vector<int> local;

            #pragma omp for nowait
            for (int i = 0; i < (int)cur.size(); i++) {
                int u = cur[i];
                for (int v : adj[u]) {
                    #pragma omp critical
                    {
                        if (!vis[v]) {
                            vis[v] = 1;
                            local.push_back(v);
                        }
                    }
                }
            }

            #pragma omp critical
            next.insert(next.end(), local.begin(), local.end());
        }

        cur = next;
    }
    cout << endl;
}

void parallelDFS(int u, int parent) {
    #pragma omp critical
    cout << u << " ";

    for (int v : adj[u]) {
        if (v != parent) {
            #pragma omp task firstprivate(v, u)
            parallelDFS(v, u);
        }
    }
    #pragma omp taskwait
}

int main() {
    // Tree edges
    adj[0] = {1, 2};
    adj[1] = {0, 3, 4};
    adj[2] = {0, 5, 6};
    adj[3] = {1};
    adj[4] = {1};
    adj[5] = {2};
    adj[6] = {2};

    parallelBFS(0);

    cout << "Parallel DFS: ";
    #pragma omp parallel
    {
        #pragma omp single
        parallelDFS(0, -1);
    }
    cout << endl;

    return 0;
}