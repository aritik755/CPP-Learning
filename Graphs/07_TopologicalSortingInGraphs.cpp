// Linear Ordering of vertices such that for every directed edge u -> v, vertex u comes before v in the order.
// Topological Sorting can be only performed for DAG(Directed Acyclic Graphs).
// It is used for solving dependency problems.
// Here we will use DFS for topological sorting. 
// It will not always give a fixed answer like normal sorting.

#include <iostream>
#include <vector>
#include <list>
#include <stack>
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

  void dfs(int src, vector<bool>& vis, stack<int>& s){
    vis[src] = true;
    list<int> neighbors = l[src];

    for(int v : neighbors){
      if(!vis[v]){
        dfs(v, vis, s);
      }
    }

    s.push(src);
  }

  void topologicalSort(){
    vector<bool> vis(V, false);
    stack<int> s;

    for(int i = 0; i < V; i++){
      if(!vis[i]){
        dfs(i, vis, s);
      }
    }

    while(s.size() > 0) {
      cout << s.top() << " ";
      s.pop();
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