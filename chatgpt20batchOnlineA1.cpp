#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct City
{
    int x, y;
};

struct Edge
{
    int src, dest, weight;
};

bool compareEdges(const Edge &a, const Edge &b)
{
    return a.weight < b.weight;
}

int calculateDistance(const City &city1, const City &city2)
{
    return abs(city1.x - city2.x) + abs(city1.y - city2.y);
}

vector<Edge> buildGraph(const vector<City> &cities)
{
    int n = cities.size();
    vector<Edge> graph;

    for (int i = 0; i < n; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            int distance = calculateDistance(cities[i], cities[j]);
            graph.push_back({i, j, distance});
        }
    }

    return graph;
}

int findParent(vector<int> &parent, int node)
{
    if (parent[node] == node)
    {
        return node;
    }
    return parent[node] = findParent(parent, parent[node]);
}

void unionNodes(vector<int> &parent, vector<int> &rank, int x, int y)
{
    int xRoot = findParent(parent, x);
    int yRoot = findParent(parent, y);

    if (rank[xRoot] < rank[yRoot])
    {
        parent[xRoot] = yRoot;
    }
    else if (rank[xRoot] > rank[yRoot])
    {
        parent[yRoot] = xRoot;
    }
    else
    {
        parent[xRoot] = yRoot;
        rank[yRoot] += 1;
    }
}

int kruskal(vector<Edge> &graph, int n)
{
    sort(graph.begin(), graph.end(), compareEdges);

    vector<int> parent(n);
    vector<int> rank(n, 0);

    for (int i = 0; i < n; ++i)
    {
        parent[i] = i;
    }

    int mstEdges = 0;
    int totalLength = 0;

    for (const Edge &edge : graph)
    {
        int srcParent = findParent(parent, edge.src);
        int destParent = findParent(parent, edge.dest);

        if (srcParent != destParent)
        {
            unionNodes(parent, rank, srcParent, destParent);
            mstEdges += 1;
            totalLength += edge.weight;
        }

        if (mstEdges == n - 1)
        {
            break;
        }
    }

    return totalLength;
}

int main()
{
    int n;
    cin >> n;

    vector<City> cities(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> cities[i].x >> cities[i].y;
    }

    vector<Edge> graph = buildGraph(cities);
    int result = kruskal(graph, n);

    cout << result << endl;

    return 0;
}
