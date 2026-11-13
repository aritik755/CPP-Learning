// Graph is a network of nodes.
// Nodes are connected through edges in the graph.
// Single node is called vertex and multiple nodes are called vertices.

// #, Types of Graphs:-
// 1. Unidirectional Graph:- Single side directing edge between the nodes.
// 2. Undirected / Bidirectional Graph:- No direction is stated between the nodes they both are directing towards each other.
// 3. Weighted Graph:- Assigning a weight to the edge.
// 4. Unweighted Graph:- No weight to the edge.

#include<iostream>
#include<vector>
#include<list>
using namespace std;

class Graph{
  int V; // No of vertices in the graph 
  list<int> *l; // int *arr (another way of declaring dynamic array)
  
public:
  Graph(int V){
    this->V = V;
    l = new list<int> [V]; // arr = new int[V];
  }

  void addEdge(int u, int v){
    l[u].push_back(v);
    l[v].push_back(u);
  }

  void printAdjList(){
    for(int i = 0; i < V; i++){
      cout << i << " : ";
      for(int neigh : l[i]){
        cout << neigh << " ";
      } 
      cout<<endl;
    }
  }
};

int main(){
  Graph g(5); // 5 vertices graph 

  g.addEdge(0,1);
  g.addEdge(1,2);
  g.addEdge(1,3);
  g.addEdge(2,3);
  g.addEdge(2,4);

  g.printAdjList();

  return 0;
}