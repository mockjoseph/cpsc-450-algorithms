// FILE: hw6_algos.cpp
// NAME: <your name>
// DATE: Fall, 2026
// DESC: Function definitions for the minimum spanning tree and 0-1
//       knapsack functions.

#include <algorithm>
#include <queue>
#include "hw6_algos.h"
//----------------------------------------------------------------------
// Minimum spanning trees
//----------------------------------------------------------------------

std::set<std::pair<int,int>> prim_mst(const WeightedGraph& g)
{
  // TODO

  return {};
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
  // TODO
  return {};
}

//----------------------------------------------------------------------
// Dynamic programming
//----------------------------------------------------------------------

Table knapsack(const std::vector<int>& values,
               const std::vector<int>& weights, int capacity)
{
  // TODO
  return {};
}

std::set<int> knapsack_items(const Table& A, const std::vector<int>& weights)
{
  // TODO
  return {};
}
