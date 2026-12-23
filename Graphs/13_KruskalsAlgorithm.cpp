// It is used to find the MST(Minimum Spanning Tree).
// Sort all the edges on the basis of their weight.
// We select the edge with min. weight but no cycle should be formed until all edges are connected.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Edge
{
public:
  int v, u, wt;

  Edge(int u, int v, int wt)
  {
    this->u = u;
    this->v = v;
    this->wt = wt;
  }

  // comparator for sorting the edges on the basis of wt
  bool operator<(const Edge &other) const
  {
    return this->wt < other.wt;
  }
};

class Graph
{
public:
  int V;
  vector<Edge> edges;
  vector<int> par, rank;

  Graph(int V)
  {
    this->V = V;
    for (int i = 0; i < V; i++)
    {
      par.push_back(i);
      rank.push_back(0);
    }
  }

  void addEdge(int u, int v, int wt)
  {
    edges.push_back(Edge(u, v, wt));
  }

  int find(int x)
  {
    if (par[x] == x)
    {
      return x;
    }
    return par[x] = find(par[x]);
  }

  void unionByRank(int a, int b)
  {
    int parA = find(a);
    int parB = find(b);

    if (parA == parB)
    {
      return;
    }
    if (rank[parA] == rank[parB])
    {
      par[parB] = parA;
      rank[parA]++;
    }
    else if (rank[parA] > rank[parB])
    {
      par[parB] = parA;
    }
    else
    {
      par[parA] = parB;
    }
  }

  void kruskalsAlgo()
  { // O(ElogE)
    sort(edges.begin(), edges.end());
    int mstCost = 0;
    int count = 0; // for counting V-1 edges

    for (int i = 0; i < edges.size() && count < V - 1; i++)
    {
      Edge e = edges[i];

      int parU = find(e.u);
      int parV = find(e.v);

      if (parU != parV)
      { // no cycle
        unionByRank(e.u, e.v);
        mstCost += e.wt;
        count++;
      }
    }

    cout << "MST Cost: " << mstCost << endl;
  }
};

int main()
{

  Graph graph(4);

  graph.addEdge(0, 1, 10);
  graph.addEdge(0, 2, 6);
  graph.addEdge(0, 3, 5);
  graph.addEdge(1, 3, 15);
  graph.addEdge(2, 3, 4);

  graph.kruskalsAlgo();

  return 0;
}