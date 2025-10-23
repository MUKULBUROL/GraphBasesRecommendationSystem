// Graph.hpp - Core Graph data structure with Node and Edge
#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <stdexcept>
#include <cmath>

using ItemID = std::string;
using UserID = std::string;

// Node represents an item in the graph
class Node {
public:
    ItemID id;
    std::string name;
    std::unordered_map<std::string, double> properties;
    
    Node(const ItemID& id, const std::string& name = "") 
        : id(id), name(name.empty() ? id : name) {}
    
    void setProperty(const std::string& key, double value) {
        properties[key] = value;
    }
    
    double getProperty(const std::string& key, double defaultValue = 0.0) const {
        auto it = properties.find(key);
        return (it != properties.end()) ? it->second : defaultValue;
    }
};

// Edge represents relationship between items
class Edge {
public:
    ItemID from;
    ItemID to;
    double weight;
    std::string type;
    
    Edge(const ItemID& from, const ItemID& to, double weight = 1.0, 
         const std::string& type = "similar")
        : from(from), to(to), weight(weight), type(type) {}
};

// Graph stores nodes and edges
class Graph {
private:
    std::unordered_map<ItemID, std::shared_ptr<Node>> nodes;
    std::unordered_map<ItemID, std::vector<Edge>> adjacencyList;
    
public:
    // Add node to graph
    void addNode(const ItemID& id, const std::string& name = "") {
        if (nodes.find(id) == nodes.end()) {
            nodes[id] = std::make_shared<Node>(id, name);
        }
    }
    
    // Add edge between nodes
    void addEdge(const ItemID& from, const ItemID& to, double weight = 1.0, 
                 const std::string& type = "similar") {
        // Ensure both nodes exist
        addNode(from);
        addNode(to);
        
        adjacencyList[from].emplace_back(from, to, weight, type);
    }
    
    // Add bidirectional edge
    void addBidirectionalEdge(const ItemID& id1, const ItemID& id2, double weight = 1.0) {
        addEdge(id1, id2, weight);
        addEdge(id2, id1, weight);
    }
    
    // Get node by ID
    std::shared_ptr<Node> getNode(const ItemID& id) const {
        auto it = nodes.find(id);
        return (it != nodes.end()) ? it->second : nullptr;
    }
    
    // Get neighbors of a node
    const std::vector<Edge>& getNeighbors(const ItemID& id) const {
        static const std::vector<Edge> empty;
        auto it = adjacencyList.find(id);
        return (it != adjacencyList.end()) ? it->second : empty;
    }
    
    // Check if node exists
    bool hasNode(const ItemID& id) const {
        return nodes.find(id) != nodes.end();
    }
    
    // Get all nodes
    const std::unordered_map<ItemID, std::shared_ptr<Node>>& getAllNodes() const {
        return nodes;
    }
    
    // Get node count
    size_t getNodeCount() const { return nodes.size(); }
    
    // Get edge count
    size_t getEdgeCount() const {
        size_t count = 0;
        for (const auto& pair : adjacencyList) {
            count += pair.second.size();
        }
        return count;
    }
    
    // Clear graph
    void clear() {
        nodes.clear();
        adjacencyList.clear();
    }
};

#endif // GRAPH_HPP