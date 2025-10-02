#pragma once

#include <iostream>
#include <map>
#include <set>
#include <unordered_map>
#include <vector>

using namespace std;

/// @brief Simple directed graph using an adjacency list.
/// @tparam VertexT vertex type
/// @tparam WeightT edge weight type
template <typename VertexT, typename WeightT>
class graph {
 private:
  unordered_map<VertexT, unordered_map<VertexT, WeightT>> list;
 public:
  /// Default constructor
  graph() {
    //unordered_map<VertexT, unordered_map<VertexT, WeightT>> list;
  }

  /// @brief Add the vertex `v` to the graph, must typically be O(1).
  /// @param v
  /// @return true if successfully added; false if it existed already
  bool addVertex(VertexT v) {
    return list.emplace(v,unordered_map<VertexT, WeightT>{}).second;
  }

  /// @brief Add or overwrite directed edge in the graph, must typically be
  /// O(1).
  /// @param from starting vertex
  /// @param to ending vertex
  /// @param weight edge weight / label
  /// @return true if successfully added or overwritten;
  ///         false if either vertices isn't in graph
  bool addEdge(VertexT from, VertexT to, WeightT weight) {
    if (list.find(from) == list.end()) {
      return false;
    }
    else if (list.find(to) == list.end()) {
      return false;
    }

    list[from][to] = weight;
    return true;
  }

  /// @brief Maybe get the weight associated with a given edge, must typically
  /// be O(1).
  /// @param from starting vertex
  /// @param to ending vertex
  /// @param weight output parameter
  /// @return true if the edge exists, and `weight` is set;
  ///         false if the edge does not exist
  bool getWeight(VertexT from, VertexT to, WeightT& weight) const {
   auto fromVer = list.find(from);

   if (fromVer == list.end()) {
    return false;
   }

   auto toVer = fromVer->second.find(to);
   if (toVer == fromVer->second.end()) {
    return false;
   }

    weight = toVer->second;
    return true;
  }

  /// @brief Get the out-neighbors of `v`. Must run in at most O(|V|).
  /// @param v
  /// @return vertices that v has an edge to
  set<VertexT> neighbors(VertexT v) const {
    set<VertexT> S;
    auto it = list.find(v);

    if (it == list.end()) {
  return {}; // empty set
}

    for (auto verticies : it->second) {
      S.insert(verticies.first);
    }
    return S;
  }

  /// @brief Return a vector containing all vertices in the graph
  vector<VertexT> getVertices() const {
    vector<VertexT> total;
    for (auto it : list) {
      total.push_back(it.first);
    }
    return total;
  }

  /// @brief Get the number of vertices in the graph. Runs in O(1).
  size_t numVertices() const {
    
    return list.size();
  }

  /// @brief Get the number of directed edges in the graph. Runs in at most
  /// O(|V|), but should be O(1).
  size_t numEdges() const {
    size_t i = 0;
    for (auto it : list) {
      i += it.second.size();
    }
    return i;
  }
};
