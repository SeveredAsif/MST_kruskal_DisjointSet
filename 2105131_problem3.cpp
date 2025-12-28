#include <bits/stdc++.h>

using namespace std;
int countt = 0;

vector<vector<pair<pair<int, int>, int>>> mstStore;
vector<pair<pair<int, int>, int>> mstOneStep;

int MST(vector<vector<int>> adj[], int V)
{
    // keep a priority queue and a visited array
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});
    int sum = 0;
    vector<int> mst;
    vector<int> visited(V, 0);
    while (!pq.empty())
    {
        auto u = pq.top();
        pq.pop();
        if (visited[u.second] == 1)
            continue;
        sum += u.first;
        visited[u.second] = 1;
        for (auto it : adj[u.second])
        {
            int adjNode = it[1];
            int wt = it[0];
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
        vector<vector<int>> adj[total];
        for (int num : chosen)
        {
            sum += edges[num - 1].second;
            vector<int> edgeAndweight;
            edgeAndweight.push_back(edges[num - 1].second);
            edgeAndweight.push_back(edges[num - 1].first.second);
            adj[edges[num - 1].first.first].push_back(edgeAndweight);
            vector<int> edgeAndweight2;
            edgeAndweight2.push_back(edges[num - 1].second);
            edgeAndweight2.push_back(edges[num - 1].first.first);
            adj[edges[num - 1].first.second].push_back(edgeAndweight2);
        }

        if (sum == mstSum)
        {
            // cout<<sum<<endl;
            vector<pair<int, pair<int, int>>> mst;
            vector<int> visited(total, 0);
            int visits = 0;
            int sum = 0;
            // DFS_VISIT(adj, n + 1, 0, visited, mst, visits, sum);
            countt++;
            //cout << countt << " : ";
            //cout << "[";
            mstOneStep.clear();
            int toggle = 0;
            for (auto x : chosen)
            {
                mstOneStep.push_back({{edges[x - 1].first.first, edges[x - 1].first.second}, edges[x - 1].second});
            }
            //std::cout << "]" << std::endl;
            mstStore.push_back(mstOneStep);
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
    vector<vector<int>> adj[n];
    vector<pair<pair<int, int>, int>> edges;
    for (int i = 0; i < m; i++)
    {
        int a, b, w;
        cin >> a >> b >> w;

        edges.push_back({{a, b}, w});
        vector<int> edgeAndweight;
        edgeAndweight.push_back(w);
        edgeAndweight.push_back(b);
        adj[a].push_back(edgeAndweight);
        vector<int> edgeAndweight2;
        edgeAndweight2.push_back(w);
        edgeAndweight2.push_back(a);
        adj[b].push_back(edgeAndweight2);
    }
    int MST_SUM = MST(adj, n );
    cout << endl;
    // cout << MST_SUM << endl;
    std::vector<int> chosen;
    //cout << "MSTs:" << endl;
    generateCombinations(chosen, 1, m, n - 1, edges, MST_SUM, n );
    vector<int> criticalEdge;
    vector<int> pseudoCritical;
    // cout << mstStore.size() << endl;
    for (int i = 0; i < edges.size(); i++)
    {
        auto edge = edges[i];
        int count = 0;
        for (int j = 0; j < mstStore.size(); j++)
        {
            for (auto x : mstStore[j])
            {
                if (edge.first.first == x.first.first && edge.first.second == x.first.second && edge.second == x.second)
                {
                    count++;
                }
            }
        }
        if (count == 0)
        {
            //cout << "none" << endl;
        }
        else if (count == mstStore.size())
        {
            // cout << "any" << endl;
            criticalEdge.push_back(i);
        }
        else
        {
            // cout << "at least one" << endl;
            pseudoCritical.push_back(i);
        }
    }
    cout << "Critical edges: [";
    int flag = 0;
    for (int x : criticalEdge)
    {
        if (flag == 0)
        {
            flag = 1;
            cout << x;
        }
        else
        {
            cout << "," << x;
        }
    }
    cout << "]" << endl;
    flag = 0;
    cout << "Pseudo critical edges: [";
    for (int x : pseudoCritical)
    {
        if (flag == 0)
        {
            flag = 1;
            cout << x;
        }
        else
        {
            cout << "," << x;
        }
    }
    cout << "]" << endl;
}