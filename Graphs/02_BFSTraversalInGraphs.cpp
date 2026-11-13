// BFS - Breadth First Search
// Travelling the immediate negihbours first.
// Mark the each visited vertex as true in BFS.
// We will use a queue and array in this method.
// This is basically a level order traversal in graphs.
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

  // BFS Traversal
  void bfs() //O(V+E) 
  {
    queue<int> Q;
    vector<bool> vis(V, false);

    Q.push(0);
    vis[0] = true;

    while (Q.size() > 0)
    {
      int u = Q.front(); // u-v
      Q.pop();

      cout << u << " ";

      for (int v : l[u])
      { // v -> immediate neighbour
        if (!vis[v])
        {
          vis[v] = true;
          Q.push(v);
        }
      }
    }
    cout << endl;
  }
};

int main()
{
  Graph g(5); // 5 vertices graph

  g.addEdge(0, 1);
  g.addEdge(1, 2);
  g.addEdge(1, 3);
  g.addEdge(2, 4);

  g.bfs();

  return 0;
}