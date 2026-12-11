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
#include<iostream>
#include<queue>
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

  AdjList reduced = g;

  for(int i = 0; i < g.vertex_count(); ++i){
    std::set<int> outE = g.out(i);
    for(int v : outE){
      reduced.remove_edge(i, v);
      if(!reachable(reduced, i, v)){
        reduced.add_edge(i, v);
      }
    }
  }

  return reduced;
}

//----------------------------------------------------------------------
// Euler paths
//----------------------------------------------------------------------

std::vector<int> euler_path(const AdjList& g)
{
  // TODO
  if(g.edge_count() == 0){
    return {};
  }
  int source = -1;
  int sources = 0;
  int sinks = 0;
  std::vector<int> path;
  for(int i = 0; i < g.vertex_count(); ++i){
    std::set<int> outE = g.out(i);
    std::set<int> inE = g.in(i);
    int diff = outE.size() - inE.size();
    //std::cout << "diff " << diff << std::endl;
    if(diff > 0){
      if(diff > 1){
        return {};
      }
      // Source found can do modified DFS here
      ++sources;
      source = i;
    }
    if(diff < 0){
      if(diff < -1){
        return {};
      }
      // Sink found dont need to do anything here dont believe
      ++sinks;
    }
  }
  if(!((sources == 0 && sinks == 0) || (sources == 1 && sinks == 1))){
    return {};
  }
  
  if(sources == 0){
    // Balanced, so just pick anything
    for(int i = 0; i < g.vertex_count(); ++i){
      if(!g.out(i).empty()){
        source = i;
      }
    }
  }

  // Modified DFS
  AdjList copy = g;
  std::map<int, int> parent;
  std::stack<int> st;
  st.push(source);

  while(!st.empty()){

    // Get value at top of stack and pop off
    int x = st.top();

    // "Dead end" vertex
    if(copy.out(x).empty()){
      path.push_back(x);
      //std::cout << "Current Path: ";
      for(int i = 0; i < path.size(); ++i){
        //std::cout << path[i] << " ";
      }
      //std::cout << std::endl;
      st.pop();
      continue;
    }

    // Out edges and take the smallest one (going smallest to largest in this)
    std::set<int> out = copy.out(x);
    int v = *out.begin();

    // Remove the edge and push
    copy.remove_edge(x, v);
    st.push(v);
    
    
  }
  std::vector<int> path_reverse;
  for(int i = path.size() - 1; i >= 0; --i){
    path_reverse.push_back(path[i]);
  }
  return path_reverse;
}

//----------------------------------------------------------------------
// Max flow
//----------------------------------------------------------------------

Network residual_network(const Network& network, const EdgeMap& flow)
{
  // TODO
  // Assuming Network.capacity is constant and flow is the current flow I will build the network from there

  // Initialize the network to work with
  Network residual = Network{AdjList(network.graph.vertex_count()), {}};

  // Assuming going to need to find source to run a DFS type on this graph
  int source = 0;

  // Look at every edge and generate residual network based on current flow and capacity
  for(int x = 0; x < network.graph.vertex_count(); ++x){
    std::set<int> ys = network.graph.out(x);
    for(int y : ys){
      int capacity = network.capacity.at({x, y});
      int curr_flow = flow.at({x,y});
      int diff = capacity - curr_flow;
      // Can send diff into y, can send curr_flow back to x, so build Network in that way
      if(diff > 0){
        residual.graph.add_edge(x, y);
        residual.capacity[{x, y}] = diff;
      }
      if(curr_flow > 0){
        residual.graph.add_edge(y, x);
        residual.capacity[{y, x}] = curr_flow;
      }
    }
  }

  // Check each edges capacity and current flow to build the network
  return residual;
}

std::vector<int> shortest_path(const AdjList& g, int s, int t)
{
  // TODO

  // Going to run a generic BFS to do this
  std::vector<int> path;
  std::map<int, int> parent;
  std::queue<int> q;
  std::vector<bool> visited;
  for(int i = 0; i < g.vertex_count(); ++i){
    //std::cout << "Visited " << i << " false" << std::endl;
    visited.push_back(false);
  }
  // We can run BFS then traverse to destination to get shortest path

  // Running BFS
  parent[s] = -1;
  visited[s] = true;
  q.push(s);
  while(!q.empty()){
    int x = q.front();
    //std::cout << x << std::endl;
    
    q.pop();
    
    for(int v : g.out(x)){
      // Need to check if we havent visited this vertex yet, inqueue if we havent
      //std::cout << "In edge loop" << std::endl;
      
      if(!visited[v]){
        //std::cout << "In if block" << std::endl;
        visited[v] = true;
        parent[v] = x;
        q.push(v);
      }
    }
  }
  if(!visited[t]){
    return {};
  }
  // Go up the tree to source
  for(int i = t; i != s; i = parent[i]){
    //std::cout << "hanging" << std::endl;
    path.push_back(i);
  }
  path.push_back(s);

  // Now need to reverse path
  std::vector<int> reverse_path;
  for(int i = path.size() - 1; i >= 0; --i){
    reverse_path.push_back(path[i]);
  }

  return reverse_path;
}

EdgeMap max_flow(const Network& network, int s, int t)
{

  EdgeMap flow_map;

  // Initialize all flows to be 0
  for(int i = 0; i < network.graph.vertex_count(); ++i){
    std::set<int> outE = network.graph.out(i);
    for(int v : outE){
      flow_map[{i, v}] = 0;
    }
  }

  while(true){
    // Generate Residual netwowrk
    Network residual = residual_network(network, flow_map);

    // Find augmenting path
    std::vector<int> augment = shortest_path(residual.graph, s, t);
    
    if(augment.empty()){
      break;
    }

    // Find the minimum flow along augmented path
    // Need to check capacity here because capacity is total amount of flow
    // that an edge can take at this time (its changed when computing residual network)
    int min = INT_MAX;
    for(int i = 0; i < augment.size() - 1; ++i){
      if(residual.capacity.at({augment[i], augment[i+1]}) < min){
        min = residual.capacity.at({augment[i], augment[i+1]});
      }
    }
    
    // Reassign the flow_map
    for(int i = 0; i < augment.size() - 1; ++i){
      if(network.graph.has_edge(augment[i], augment[i+1])){
        flow_map.at({augment[i], augment[i + 1]}) += min;
      }else{
        flow_map.at({augment[i + 1], augment[i]}) -= min;
      }
    }
  }

  
  return flow_map;
}

int flow_value(const AdjList& g, const EdgeMap& flow, int s)
{
  // TODO
  // Get the out-edges of s and return sum of flow
  std::set<int> outE = g.out(s);
  int total_flow = 0;
  for(int v : outE){
    total_flow += flow.at({s,v});
  }
  return total_flow;
}
