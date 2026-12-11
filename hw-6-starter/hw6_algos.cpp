// FILE: hw6_algos.cpp
// NAME: Joseph Mock
// DATE: Fall, 2026
// DESC: Function definitions for the minimum spanning tree and 0-1
//       knapsack functions.

#include <algorithm>
#include<iostream>
#include <queue>
#include "hw6_algos.h"
//----------------------------------------------------------------------
// Minimum spanning trees
//----------------------------------------------------------------------

std::set<std::pair<int,int>> prim_mst(const WeightedGraph& g)
{
  // Base case that makes algo break
  if(g.graph.vertex_count() == 0 || g.graph.vertex_count() == 1){
    return {};
  }

  // Initialize MST and queue for edges and exclusion set
  // Set will always be sorted, so we can just pull the 
  std::set<std::tuple<int, int, int>> min_edges;
  std::set<int> xset;
  std::set<std::pair<int, int>> mst;
  
  // Choose s, calling it u here, to be starting vertex 0, and v to be not in xset for sure
  int u = 0;
  int v = -1;
  
  // Find initialize the set
  for(int i : g.graph.adj(u)){
    min_edges.insert({g.weight.at({u, i}), u, i});
  }

  
  xset.insert(u);
  while(!min_edges.empty()){
    // Set to begin of set
    auto [val, u, v] = *min_edges.begin();
    if(xset.count(v) > 0){
      min_edges.erase(min_edges.begin());
      continue;
    }
    for(int i : g.graph.adj(v)){
      if(xset.count(i) == 0){
        min_edges.insert({g.weight.at({v, i}), v, i});
      }
    }
    xset.insert(v);
    if(u < v){
      mst.insert({u, v});
    }else{
      mst.insert({v, u});
    }
  }
  
  return mst;
}

std::vector<std::tuple<int,int,int>> sorted_edges(const WeightedGraph& g)
{
  std::vector<std::tuple<int,int,int>> edges;
  for (int x = 0; x < g.graph.vertex_count(); ++x)
    for (int y : g.graph.out(x))
      if (x < y)
        edges.push_back({g.weight.at({x, y}), x, y});
  std::sort(edges.begin(), edges.end());
  return edges;
}

bool connected(const AdjList& g, int x, int y)
{
  std::vector<bool> visited;
  std::queue<int> q;

  // Mark all vertices not visited
  for(int i = 0; i < g.vertex_count(); i++){
    if(g.has_vertex(i)){
      visited.push_back(false);
    }
  }

  // Classic DFS with stopping case
  q.push(x);
  while(!q.empty()){
    int v = q.front();
    q.pop();
    for(int u : g.adj(v)){
      if(u == y){
        return true;
      }
      if(!visited[u]){
        visited[u] = true;
        q.push(u);
      }
    }
  }
  return false;
}

std::set<std::pair<int,int>> kruskal_mst(const WeightedGraph& g)
{
  // Initialize MST
  WeightedGraph mst{g.graph.vertex_count(), EdgeMap()};
  
  // Sort edges by weight
  std::vector<std::tuple<int, int, int>> sorted_e = sorted_edges(g);

  // Iterate through sorted edges, add to graph if they do not make graph cyclic
  for(auto [val, u, v] : sorted_e){

    // if u and v are already connected somehow, adding the edge u -> v
    if(!connected(mst.graph, u, v)){
      mst.graph.add_edge(u, v);
    }
    mst.weight[{u, v}] = val;
  }

  // Create the set for edges and assign them to the graph's edges in the MST
  std::set<std::pair<int, int>> edges;
  for(int i = 0; i < mst.graph.vertex_count(); ++i){
    for(int v : mst.graph.out(i)){
      edges.insert({i, v});
      //std::cout << i << " -> " << v;
    }
  }
  //std::cout << std::endl;
  return edges;
}

//----------------------------------------------------------------------
// Dynamic programming
//----------------------------------------------------------------------

Table knapsack(const std::vector<int>& values,
               const std::vector<int>& weights, int capacity)
{
  // TODO
  Table A(values.size() + 1, std::vector<int>(capacity + 1));
  
  for(int i = 1; i <= values.size(); ++i){
    for(int w = 0; w <= capacity; ++w){
      if(weights[i - 1] > w){
        A[i][w] = A[i - 1][w]; 
      }
      else{
        A[i][w] = std::max(A[i -1][w], A[i - 1][w - weights[i - 1]] + values[i - 1]);
      }
    }
  }
  /*
  for(int i = 0; i <= values.size(); ++i){
    for(int j = 0; j <= capacity; ++j){
      std::cout << A[i][j] << ", ";
    }
    std::cout << std::endl;
  }*/
  return A;
}

std::set<int> knapsack_items(const Table& A, const std::vector<int>& weights)
{
  // Need to return which items go into the sack based on the max-value knapsack
  std::set<int> items;
  int capacity = A[0].size() - 1;
  int n = A.size() - 1;
  int curr_capacity = A[n][capacity];
  for(int i = A.size() - 1; i > 0; --i){
    if(A[i][capacity] != A[i - 1][capacity]){
      items.insert(i - 1);
      capacity -= weights[i - 1];
    }
  }
  return items;
}
