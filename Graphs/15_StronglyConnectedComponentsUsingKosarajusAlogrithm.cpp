// Strongly Connected Components(SCC)
// A SCC is a group of vertices where every vertex is reachable from every other vertex in the same group.

// Steps:-
// 1. Get nodes in stack(Topological sort).
// 2. Transpose the Graph.
// 3. Do DFS according to stack nodes on Transpose Graph.

#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class Graph
{
public:
  int V;
  vector<vector<int>> adj;

  Graph(int V)
  {
    this->V = V;
    adj.resize(V);
  }

  void addEdge(int u, int v)
  {
    adj[u].push_back(v);
  }

  void topoSort(int curr, vector<bool> &vis, stack<int> &st)
  {
    vis[curr] = true;

    for (int v : adj[curr])
    {
      if (!vis[v])
      {
        topoSort(v, vis, st);
      }
    }

    st.push(curr);
  }

  void dfs(int curr, vector<bool> &vis, vector<vector<int>> &transpose)
  {
    vis[curr] = true;
    cout << curr << " ";

    for (int v : transpose[curr])
    {
      if (!vis[v])
      {
        dfs(v, vis, transpose);
      }
    }
  }

  void kosaraju() // TC : O(V+E)
  { 
    // Step 1 : Topological Sorted Order in a stack. ==> O(V+E)
    vector<bool> vis(V, false);
    stack<int> st;

    for (int i = 0; i < V; i++)
    {
      if (!vis[i])
      {
        topoSort(i, vis, st);
      }
    }

    // Step 2 :- Transpose Graph ==> O(V+E)
    vector<vector<int>> transpose(V);

    for (int u = 0; u < V; u++)
    { // u --> v
      vis[u] = false;
      for (int v : adj[u])
      {
        transpose[v].push_back(u); // v --> u
      }
    }

    // Step 3 :- DFS on Tranposed Graph ==> O(V+E)
    cout << "Printing SCC: " << endl;

    while (st.size() > 0)
    {
      for (int i = 0; i < V; i++)
      {
        int curr = st.top();
        st.pop();

        if (!vis[curr])
        {
          dfs(curr, vis, transpose); // SCC print
          cout << endl;
        }
      }
    }
  }
};

int main()
{

  Graph graph(5);

  graph.addEdge(0, 2);
  graph.addEdge(0, 3);
  graph.addEdge(2, 1);
  graph.addEdge(1, 0);
  graph.addEdge(3, 4);

  graph.kosaraju();

  return 0;
}