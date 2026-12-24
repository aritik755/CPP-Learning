// Floyd Warshall Algorithm is used to find the shortest distance between every pair of vertices in a weighted graphs.
// It is a DP(Dynamic Programming) based algorithm can be used for directed, undirected, +ve and -ve weighted graphs.
// It cannot be used for negative weighted cycles.

#include <iostream>
#include <vector>

using namespace std;

class Graph
{
public:
  int V;
  vector<vector<pair<int, int>>> adj;

  Graph(int V)
  {
    this->V = V;
    adj.resize(V);
  }

  void addEdge(int u, int v, int wt)
  {
    adj[u].push_back({v, wt});
  }

  void floydWarshall()
  {                      // TC : O(V^3)
    const int INF = 1e9; // 1 billon(basically infinity)

    vector<vector<int>> dist(V, vector<int>(V, INF));

    for (int i = 0; i < V; i++)
    {
      dist[i][i] = 0;
    }

    for (int u = 0; u < V; u++)
    {
      for (auto edge : adj[u])
      {
        int v = edge.first;
        int wt = edge.second;
        dist[u][v] = wt;
      }
    }

    // Core Logic
    for (int k = 0; k < V; k++)
    {
      for (int i = 0; i < V; i++)
      {
        for (int j = 0; j < V; j++)
        {
          dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        }
      }
    }

    // Output Printing
    for (int i = 0; i < V; i++)
    {
      for (int j = 0; j < V; j++)
      {
        if (dist[i][j] == INF)
        {
          cout << "INF" << " ";
        }
        else
        {
          cout << dist[i][j] << " ";
        }
      }
      cout << endl;
    }

    // Checking Negative Weighted Cycles (dist[i][i] < 0)
    for (int i = 0; i < V; i++)
    {
      if (dist[i][i] < 0)
      {
        cout << "Negative Weighted Cycle Detected" << endl;
        break;
      }
    }
  }
};

int main()
{

  Graph graph(4);

  graph.addEdge(0, 1, 4);
  graph.addEdge(0, 2, 11);
  graph.addEdge(1, 2, 2);
  graph.addEdge(1, 3, 8);
  graph.addEdge(2, 3, 3);
  // graph.addEdge(3, 1, -8); // For Negative Cycle Testing 

  graph.floydWarshall();

  return 0;
}