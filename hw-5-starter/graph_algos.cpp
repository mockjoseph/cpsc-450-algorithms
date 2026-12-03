// FILE: graph_algos.cpp
// NAME: Joseph Mock
// DATE: Fall, 2026
// DESC: Function definitions for the transitive reduction, Euler path,
//       and max flow functions.

#include <algorithm>
#include <cstdlib>
#include <queue>
#include <stack>
#include "graph_algos.h"

//----------------------------------------------------------------------
// Transitive reduction
//----------------------------------------------------------------------

bool reachable(const AdjList& g, int x, int y)
{
  std::map<int, int> dfs = dfs_recursive(g, x);
  for(std::pair<int, int> pair : dfs){
    if(pair.first == y || pair.second == y){
      return true;
    }
  }
  return false;
}

AdjList irreducible_kernel(const AdjList& g)
{
  // TODO
  AdjList kernel = g;

  int count = g.vertex_count();
  for(int i = 0; i < count; ++i){
    for(int v : g.out(i)){
      kernel.remove_edge(i, v);
      if(!reachable(kernel, i, v)){
        kernel.add_edge(i, v);
      }
    }
  }
  
  return kernel;
}

std::vector<int> component_ids(const std::set<std::set<int>>& components)
{
  std::vector<int> comp_ids;
  
  // Initialize the vector size so that we can utilize
  for(std::set<int> s : components){
    for(int v : s){
      comp_ids.push_back(0);
    }
  }

  int oloop = 0;
  for(std::set<int> s : components){
    for(int v : s){
      comp_ids[v] = oloop;
    }
    ++oloop;
  }
  return comp_ids;
}

AdjList condensation(const AdjList& g, const std::vector<int>& ids)
{
  // TODO
  // First need to initialize condensation graph with number of components
  int numComps = 0;
  for(int i = 0; i < ids.size(); ++i){
    if(ids[i] > numComps){
      numComps = ids[i];
    }
  }
  ++numComps;

  // Set condensed graph
  AdjList condensed(numComps);

  // Now need to figure out how compoonents connect
  for(int i = 0; i < g.vertex_count(); ++i){
    std::set<int> outE = g.out(i);
    for(int v : outE){
      if(ids[v] != ids[i] && !condensed.has_edge(ids[i], ids[v])){
        // Component connection and not yet addd to graph
        condensed.add_edge(ids[i], ids[v]);
      }
    }
  }

  return condensed;
}

AdjList transitive_reduction(const AdjList& g)
{
  // TODO
  return AdjList(g.vertex_count());
}

//----------------------------------------------------------------------
// Euler paths
//----------------------------------------------------------------------

std::vector<int> euler_path(const AdjList& g)
{
  // TODO
  return {};
}

//----------------------------------------------------------------------
// Max flow
//----------------------------------------------------------------------

Network residual_network(const Network& network, const EdgeMap& flow)
{
  // TODO
  return Network{AdjList(network.graph.vertex_count()), {}};
}

std::vector<int> shortest_path(const AdjList& g, int s, int t)
{
  // TODO
  return {};
}

EdgeMap max_flow(const Network& network, int s, int t)
{
  // TODO
  return {};
}

int flow_value(const AdjList& g, const EdgeMap& flow, int s)
{
  // TODO
  return 0;
}
