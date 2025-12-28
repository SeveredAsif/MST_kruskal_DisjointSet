#include <bits/stdc++.h>

using namespace std;
int countt = 0;

double MST(vector<vector<double>> adj[], int V,double q)
{
    // keep a priority queue and a visited array
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    pq.push({0, 0});
    double sum = 0;
    vector<int> mst;
    vector<int> visited(V, 0);
    while (!pq.empty())
    {
        auto u = pq.top();
        pq.pop();
        if (visited[u.second] == 1)
            continue;
        sum += u.first;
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

void DFS_VISIT(vector<vector<int>> adj[], int N, int i, vector<int> &visited, vector<pair<int, pair<int, int>>> &mst, int &visits, int &sum)
{
    visited[i] = 1;
    visits++;

    for (auto x : adj[i])
    {
        if (!visited[x[1]])
        {
            sum += x[0];
            mst.push_back({i, {x[1], x[0]}});
            DFS_VISIT(adj, N, x[1], visited, mst, visits, sum);
        }
    }
}

void generateCombinations(std::vector<int> &chosen, int start, int n, int k, vector<pair<pair<int, int>, int>> edges, int mstSum, int total)
{
    if (k == 0)
    {
        // Print the combination

        int sum = 0;
        // cout<<"surprise"<<endl;
        vector<vector<int>> adj[n];
        for (int num : chosen)
        {
            // std::cout << num << " ";
            sum += edges[num - 1].second;
            for (int i = 0; i < n + 1; i++)
            {
                vector<int> edgeAndweight;
                edgeAndweight.push_back(edges[num - 1].second);
                edgeAndweight.push_back(edges[num - 1].first.second);
                adj[edges[num - 1].first.first].push_back(edgeAndweight);
                vector<int> edgeAndweight2;
                edgeAndweight2.push_back(edges[num - 1].second);
                edgeAndweight2.push_back(edges[num - 1].first.first);
                adj[edges[num - 1].first.second].push_back(edgeAndweight2);
            }
        }

        if (sum == mstSum)
        {
            // cout<<sum<<endl;
            vector<pair<int, pair<int, int>>> mst;
            vector<int> visited(n + 1, 0);
            int visits = 0;
            int sum = 0;
            DFS_VISIT(adj, n + 1, 0, visited, mst, visits, sum);
            if (visits == total)
            {
                countt++;
                cout << countt << " : ";
                cout << "[";
                int toggle = 0;
                for (auto x : chosen)
                {
                    if (toggle == 1)
                    {
                        cout << ",[" << edges[x - 1].first.first << "," << edges[x - 1].first.second << "," << edges[x - 1].second << "]";
                    }
                    else
                    {
                        toggle = 1;
                        cout << "[" << edges[x - 1].first.first << "," << edges[x - 1].first.second << "," << edges[x - 1].second << "]";
                    }
                }
                std::cout << "]" << std::endl;
            }
        }

        return;
    }

    for (int i = start; i <= n; ++i)
    {
        chosen.push_back(i);
        // cout<<i<<" here "<<k<<endl;
        generateCombinations(chosen, i + 1, n, k - 1, edges, mstSum, total);
        chosen.pop_back();
    }
}

int main()
{
    int n, m;
    cin >> n >> m;
    double q;
    cin>>q;
    vector<vector<double>> adj[n];
    vector<pair<pair<int, int>, double>> edges;
    for (int i = 0; i < m; i++)
    {
        int a, b, w;
        cin >> a >> b >> w;

        edges.push_back({{a, b}, w+q});
        vector<double> edgeAndweight;
        edgeAndweight.push_back(w);
        edgeAndweight.push_back(b);
        adj[a].push_back(edgeAndweight);
        vector<double> edgeAndweight2;
        edgeAndweight2.push_back(w);
        edgeAndweight2.push_back(a);
        adj[b].push_back(edgeAndweight2);
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            vector<double> edgeAndweight;
            edgeAndweight.push_back(q);
            edgeAndweight.push_back(j);
            adj[i].push_back(edgeAndweight);
        }
    }
    double MST_SUM = MST(adj, n,q);
    cout << endl;
    cout << MST_SUM << endl;
}