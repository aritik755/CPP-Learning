// DFS - Depth First Search
// Keep going to first unvisited neighbour.
#include <iostream>
#include <vector>
#include <list>
#include <queue>
using namespace std;

class Graph
{
  int V;        // No of vertices in the graph
  list<int> *l; // int *arr (another way of declaring dynamic array)

public:
  Graph(int V)
  {
    this->V = V;
    l = new list<int>[V]; // arr = new int[V];
  }

  void addEdge(int u, int v)
  {
    l[u].push_back(v);
    l[v].push_back(u);
  }

  // DFS Traversal
  void dfsHelper(int u, vector<bool> &vis)
  {
    cout << u << " ";
    vis[u] = true;

    for (int v : l[u])
    {
      if (!vis[v])
      {
        dfsHelper(v, vis);
      }
    }
  }

  void dfs() // O(V+E)
  {
    int src = 0;
    vector<bool> vis(V, false);

    for (int i = 0; i < V; i++)
    {
      if (!vis[i])
      {
        dfsHelper(src, vis);
      }
    }
  }
};

int main()
{
  Graph g(5); // 5 vertices graph

  g.addEdge(0, 1);
  g.addEdge(1, 2);
  g.addEdge(1, 3);
  g.addEdge(2, 4);

  g.dfs();

  return 0;
}