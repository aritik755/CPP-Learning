#include <iostream>
#include <vector>
#include <list>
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
    l[u].push_back(v); // only for directed edges
  }

  bool isCycleDirDFS(int src, vector<bool> &vis, vector<bool> &recPath) // DFS Algo // O(V+E)
  {
    vis[src] = true;
    recPath[src] = true;
    list<int> neighbors = l[src];

    for (int v : neighbors)
    {
      if (!vis[v])
      {
        if (isCycleDirDFS(v, vis, recPath))
        {
          return true;
        }
      }
      else if (recPath[v])
      {
        return true;
      }
    }

    recPath[src] = false;
    return false;
  }

  bool isCycle()
  {
    vector<bool> vis(V, false);
    vector<bool> recPath(V, false);

    for (int i = 0; i < V; i++)
    {
      if (!vis[i])
      {
        if (isCycleDirDFS(i, vis, recPath))
        {
          return true;
        }
      }
    }

    return false;
  }
};

int main()
{
  Graph g(5); // 5 vertices graph

  g.addEdge(1, 0);
  g.addEdge(0, 2);
  g.addEdge(2, 3);
  g.addEdge(3, 0);

  cout << g.isCycle() << endl;

  return 0;
}