#include <bits/stdc++.h>

using namespace std;
int countt = 0;

double MST(vector<vector<int>> adj[], int V)
{
    // keep a priority queue and a visited array
    priority_queue<pair<int, int>, vector<pair<int, int>>> pq;
    pq.push({1, 0});
    int sum = 1;
    vector<int> mst;
    vector<int> visited(V, 0);
    while (!pq.empty())
    {
        auto u = pq.top();
        pq.pop();
        if (visited[u.second] == 1)
            continue;
        sum *= u.first;
        cout<<u.first<<endl;
        // cout << u.first << " " << u.second << endl;
        visited[u.second] = 1;
        for (auto it : adj[u.second])
        {
            auto adjNode = it[1];
            auto wt = it[0];
            if (visited[adjNode] == 0)
            {
                pq.push({wt, adjNode});
            }
        }
    }
    return sum;
}

int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj[n];
    for (int i = 0; i < m; i++)
    {
        int a, b, w;
        cin >> a >> b >> w;
        vector<int> edgeAndweight;
        edgeAndweight.push_back(w);
        edgeAndweight.push_back(b);
        adj[a].push_back(edgeAndweight);
        vector<int> edgeAndweight2;
        edgeAndweight2.push_back(w);
        edgeAndweight2.push_back(a);
        adj[b].push_back(edgeAndweight2);
    }
    int MST_SUM = MST(adj, n);
    cout << endl;
    cout << MST_SUM << endl;
}
