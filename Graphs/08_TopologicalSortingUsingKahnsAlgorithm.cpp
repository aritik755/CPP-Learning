// This topological sorting is performed by BFS.
// Here we will calculate indegree(no. of incomming edges to the nodes).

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
    l[u].push_back(v); // only for directed edges
  }

  void topologicalSort()
  { // O(V+E)
    vector<int> result;

    // Calculation of indegree
    vector<int> indegree(V, 0);
    for (int u = 0; u < V; u++)
    {
      for (int v : l[u])
      {
        indegree[v]++;
      }
    }

    // Pushing values in queue with indegree = 0
    queue<int> q;
    for (int i = 0; i < V; i++)
    {
      if (indegree[i] == 0)
      {
        q.push(i);
      }
    }

    // BFS
    while (q.size() > 0)
    {
      int curr = q.front();
      q.pop();
      result.push_back(curr);

      for (int v : l[curr])
      {
        indegree[v]--;
        if (indegree[v] == 0)
        {
          q.push(v);
        }
      }
    }

    // result
    for (int val : result)
    {
      cout << val << " ";
    }
  }
};

int main()
{
  Graph g(6); // 6 vertices graph

  g.addEdge(5, 0);
  g.addEdge(5, 2);
  g.addEdge(4, 1);
  g.addEdge(4, 0);
  g.addEdge(3, 1);
  g.addEdge(2, 3);

  g.topologicalSort();

  return 0;
}
