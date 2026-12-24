// Articulation Point is a node whose removal disconnects the graph.
// Here we will use Trajan's Algorithm that we also used to find bridge in the graph.
// Bridge is a edge in graph whose removal increases the number of connected componenets in the graph. (if(low[v] > dt[u]))
// Firstly we use discovery time dt[] of each vertex dt means visiting the node first time in the graph.
// Secondly we track low[] of each node/ vertex means lowest dt for all nodes reachable by a node to rest of the nodes.(include node itself)

/* Problem: Finding Critical Nodes (Articulation Points) in a Network
 A telecom company is connecting N exchanges (numbered 1 to N) using bidirectional cables.
 Every exchange can reach every other exchange, either directly or through other exchanges.
 Sometimes a power failure shuts down an exchange.
 An exchange is considered "critical" if removing it disconnects some of the remaining exchanges from each other.
 Task: Write a program to count the total number of critical exchanges in each network.

 Input Format:
 - The input contains multiple network blocks.
 - Each block begins with an integer N (less than 100), representing the number of exchanges.
 - The next lines (up to N) define the connections: the first number is an exchange, followed by the exchanges directly connected to it.
 - Numbers on a line are separated by single spaces.
 - Each block terminates with a line containing a single '0'.
 - The entire input ends with a block where N = 0.

 Output Format:
 - For each network block (excluding the terminating N = 0), print a single line with the count of critical exchanges.*/

#include <iostream>
#include <vector>
#include <set>
using namespace std;

class Graph
{
public:
  vector<vector<int>> adj;
  int V;

  int time;
  vector<int> dt, low;

  Graph(int V)
  {
    this->V = V;
    adj.resize(V);
  }

  void addEdge(int u, int v)
  {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  void dfs(int u, int parU, set<int> &cp)
  {
    dt[u] = low[u] = ++time;
    int children = 0;

    for (int i = 0; i < adj[u].size(); i++)
    {
      int v = adj[u][i];

      if (dt[v] == -1)
      {
        children++;
        dfs(v, u, cp);
        // Update Low
        low[u] = min(low[u], low[v]);

        if (parU != -1 && low[v] >= dt[u])
        { // ARTICULATION/ CRITICAL POINT
          cp.insert(u);
        }
      }
      else if (v != parU)
      {
        low[u] = min(low[u], dt[v]);
      }
    }

    if (parU == -1 && children > 1)
    { // ARTICULATION/ CRITICAL POINT
      cp.insert(u);
    }
  }

  int articulationPoints()
  {
    time = 0;
    dt.resize(V, -1); // dt == -1 ==> unvisted node
    low.resize(V);

    set<int> criticalPoints;

    for (int i = 0; i < V; i++)
    {
      if (dt[i] == -1)
      {
        dfs(i, -1, criticalPoints);
      }
    }

    // Print the critical points
    cout << "Values : ";
    for (auto val : criticalPoints)
    {
      cout << val << " ";
    }
    cout << endl;

    return criticalPoints.size();
  }
};

int main()
{

  Graph graph(6);

  graph.addEdge(1, 0);
  graph.addEdge(1, 2);
  graph.addEdge(4, 3);
  graph.addEdge(4, 5);
  graph.addEdge(4, 1);

  cout << "No. of Articulation Points in graph: " << graph.articulationPoints() << endl;

  return 0;
}