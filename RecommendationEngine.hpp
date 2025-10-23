// RecommendationEngine.hpp - Main recommendation engine with algorithms
#ifndef RECOMMENDATION_ENGINE_HPP
#define RECOMMENDATION_ENGINE_HPP

#include "Graph.hpp"
#include "SimilarityMetrics.hpp"
#include <queue>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>

// Recommendation result
struct Recommendation {
    ItemID itemId;
    std::string itemName;
    double score;
    std::string reason;
    
    Recommendation(const ItemID& id, const std::string& name, double score, 
                   const std::string& reason = "")
        : itemId(id), itemName(name), score(score), reason(reason) {}
    
    bool operator<(const Recommendation& other) const {
        return score > other.score; // Higher score first
    }
};

// Configuration
struct Config {
    double decayFactor = 0.85;
    size_t maxTraversalDepth = 3;
    double minSimilarityThreshold = 0.5;
    bool enableCaching = true;
    
    void print() const {
        std::cout << "Configuration:\n"
                  << "  Decay Factor: " << decayFactor << "\n"
                  << "  Max Depth: " << maxTraversalDepth << "\n"
                  << "  Min Threshold: " << minSimilarityThreshold << "\n"
                  << "  Caching: " << (enableCaching ? "ON" : "OFF") << "\n";
    }
};

// Statistics
struct Statistics {
    size_t totalRecommendations = 0;
    double avgRecommendationTime = 0.0;
    size_t graphNodes = 0;
    size_t graphEdges = 0;
    size_t cacheHits = 0;
    size_t cacheMisses = 0;
    
    void print() const {
        std::cout << "\nStatistics:\n"
                  << "  Total Recommendations: " << totalRecommendations << "\n"
                  << "  Avg Time: " << avgRecommendationTime << " ms\n"
                  << "  Graph Nodes: " << graphNodes << "\n"
                  << "  Graph Edges: " << graphEdges << "\n"
                  << "  Cache Hits: " << cacheHits << "\n"
                  << "  Cache Misses: " << cacheMisses << "\n";
    }
};

// User interaction record
struct UserInteraction {
    UserID userId;
    ItemID itemId;
    double rating;
    std::string interactionType; // "view", "purchase", "rating"
    
    UserInteraction(const UserID& user, const ItemID& item, double rating,
                   const std::string& type = "rating")
        : userId(user), itemId(item), rating(rating), interactionType(type) {}
};

// Main Recommendation Engine
class RecommendationEngine {
private:
    Graph graph;
    std::unique_ptr<SimilarityMetric> similarityMetric;
    Config config;
    Statistics stats;
    
    // User interaction history
    std::unordered_map<UserID, std::vector<UserInteraction>> userHistory;
    
    // Cache for similarity scores
    std::unordered_map<std::string, double> similarityCache;
    
    // Helper: Generate cache key
    std::string getCacheKey(const ItemID& id1, const ItemID& id2) const {
        return (id1 < id2) ? (id1 + ":" + id2) : (id2 + ":" + id1);
    }
    
    // Helper: Get similarity from cache or calculate
    double getSimilarity(const ItemID& id1, const ItemID& id2) {
        if (!config.enableCaching) {
            stats.cacheMisses++;
            return calculateSimilarity(id1, id2);
        }
        
        std::string key = getCacheKey(id1, id2);
        auto it = similarityCache.find(key);
        
        if (it != similarityCache.end()) {
            stats.cacheHits++;
            return it->second;
        }
        
        stats.cacheMisses++;
        double sim = calculateSimilarity(id1, id2);
        similarityCache[key] = sim;
        return sim;
    }
    
    // Calculate similarity between two items
    double calculateSimilarity(const ItemID& id1, const ItemID& id2) {
        auto node1 = graph.getNode(id1);
        auto node2 = graph.getNode(id2);
        
        if (!node1 || !node2) return 0.0;
        
        // Use properties as feature vectors
        std::unordered_set<std::string> allKeys;
        for (const auto& pair : node1->properties) allKeys.insert(pair.first);
        for (const auto& pair : node2->properties) allKeys.insert(pair.first);
        
        if (allKeys.empty()) {
            // Fallback: Use co-occurrence based similarity
            const auto& neighbors1 = graph.getNeighbors(id1);
            const auto& neighbors2 = graph.getNeighbors(id2);
            
            std::unordered_set<ItemID> set1, set2;
            for (const auto& edge : neighbors1) set1.insert(edge.to);
            for (const auto& edge : neighbors2) set2.insert(edge.to);
            
            size_t intersection = 0;
            for (const auto& id : set1) {
                if (set2.count(id)) intersection++;
            }
            
            size_t unionSize = set1.size() + set2.size() - intersection;
            return (unionSize > 0) ? static_cast<double>(intersection) / unionSize : 0.0;
        }
        
        std::vector<double> vec1, vec2;
        for (const auto& key : allKeys) {
            vec1.push_back(node1->getProperty(key, 0.0));
            vec2.push_back(node2->getProperty(key, 0.0));
        }
        
        return similarityMetric->calculate(vec1, vec2);
    }
    
public:
    RecommendationEngine() {
        similarityMetric = std::make_unique<CosineSimilarity>();
    }
    
    // Set similarity metric
    void setSimilarityMetric(std::unique_ptr<SimilarityMetric> metric) {
        similarityMetric = std::move(metric);
        similarityCache.clear(); // Invalidate cache
    }
    
    // Set configuration
    void setConfiguration(const Config& cfg) {
        config = cfg;
        if (!config.enableCaching) {
            similarityCache.clear();
        }
    }
    
    // Add item to graph
    void addItem(const ItemID& id, const std::string& name = "") {
        graph.addNode(id, name);
    }
    
    // Add item with properties
    void addItem(const ItemID& id, const std::string& name, 
                const std::unordered_map<std::string, double>& properties) {
        graph.addNode(id, name);
        auto node = graph.getNode(id);
        if (node) {
            for (const auto& pair : properties) {
                node->setProperty(pair.first, pair.second);
            }
        }
    }
    
    // Add user interaction
    void addUserInteraction(const UserID& userId, const ItemID& itemId, 
                           double rating, const std::string& type = "rating") {
        userHistory[userId].emplace_back(userId, itemId, rating, type);
        
        // Update graph edges based on user behavior
        if (userHistory[userId].size() > 1) {
            const auto& history = userHistory[userId];
            size_t n = history.size();
            
            // Connect recent interactions
            for (size_t i = std::max(0, static_cast<int>(n) - 5); i < n - 1; ++i) {
                graph.addBidirectionalEdge(history[i].itemId, history[n-1].itemId, 
                                          0.3 * (history[i].rating + history[n-1].rating) / 2.0);
            }
        }
    }
    
    // Build similarity graph
    void buildSimilarityGraph(double threshold = 0.5) {
        const auto& nodes = graph.getAllNodes();
        std::vector<ItemID> itemIds;
        
        for (const auto& pair : nodes) {
            itemIds.push_back(pair.first);
        }
        
        std::cout << "Building similarity graph for " << itemIds.size() << " items...\n";
        
        for (size_t i = 0; i < itemIds.size(); ++i) {
            for (size_t j = i + 1; j < itemIds.size(); ++j) {
                double sim = getSimilarity(itemIds[i], itemIds[j]);
                
                if (sim >= threshold) {
                    graph.addBidirectionalEdge(itemIds[i], itemIds[j], sim);
                }
            }
            
            if ((i + 1) % 10 == 0) {
                std::cout << "  Processed " << (i + 1) << "/" << itemIds.size() << " items\r" << std::flush;
            }
        }
        
        std::cout << "\nSimilarity graph built with " << graph.getEdgeCount() << " edges.\n";
    }
    
    // Graph-based recommendation
    std::vector<Recommendation> recommend(const UserID& userId, 
                                         const std::vector<ItemID>& likedItems,
                                         size_t topK = 10,
                                         double threshold = 0.5) {
        auto startTime = std::chrono::high_resolution_clock::now();
        
        // Priority queue for weighted traversal
        using ScoredItem = std::pair<double, ItemID>;
        std::priority_queue<ScoredItem> pq;
        
        std::unordered_set<ItemID> visited(likedItems.begin(), likedItems.end());
        std::unordered_map<ItemID, double> itemScores;
        
        // Initialize with liked items
        for (const auto& itemId : likedItems) {
            if (!graph.hasNode(itemId)) continue;
            
            const auto& neighbors = graph.getNeighbors(itemId);
            for (const auto& edge : neighbors) {
                if (visited.count(edge.to)) continue;
                pq.push({edge.weight, edge.to});
            }
        }
        
        // Traverse graph with decay
        size_t depth = 0;
        while (!pq.empty() && depth < config.maxTraversalDepth) {
            auto [score, itemId] = pq.top();
            pq.pop();
            
            if (visited.count(itemId)) continue;
            visited.insert(itemId);
            
            // Accumulate score
            itemScores[itemId] += score * std::pow(config.decayFactor, depth);
            
            // Add neighbors to queue
            const auto& neighbors = graph.getNeighbors(itemId);
            for (const auto& edge : neighbors) {
                if (visited.count(edge.to)) continue;
                pq.push({score * edge.weight * config.decayFactor, edge.to});
            }
            
            depth++;
        }
        
        // Convert to recommendations
        std::vector<Recommendation> recommendations;
        for (const auto& pair : itemScores) {
            if (pair.second >= threshold) {
                auto node = graph.getNode(pair.first);
                if (node) {
                    recommendations.emplace_back(pair.first, node->name, pair.second,
                                                "Graph-based similarity");
                }
            }
        }
        
        // Sort and get top-K
        std::sort(recommendations.begin(), recommendations.end());
        if (recommendations.size() > topK) {
            std::vector<Recommendation> topRecs(recommendations.begin(), 
                                                recommendations.begin() + topK);
            recommendations = std::move(topRecs);
        }
        
        // Update statistics
        auto endTime = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        
        stats.totalRecommendations++;
        stats.avgRecommendationTime = 
            (stats.avgRecommendationTime * (stats.totalRecommendations - 1) + elapsed) 
            / stats.totalRecommendations;
        stats.graphNodes = graph.getNodeCount();
        stats.graphEdges = graph.getEdgeCount();
        
        return recommendations;
    }
    
    // Load data from CSV
    void loadFromCSV(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        
        std::string line;
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string id, name;
            
            std::getline(ss, id, ',');
            std::getline(ss, name, ',');
            
            if (!id.empty()) {
                addItem(id, name);
            }
        }
        
        file.close();
        std::cout << "Loaded " << graph.getNodeCount() << " items from " << filename << "\n";
    }
    
    // Load interactions from CSV
    void loadInteractionsFromCSV(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        
        std::string line;
        std::getline(file, line); // Skip header
        
        size_t count = 0;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string userId, itemId, ratingStr;
            
            std::getline(ss, userId, ',');
            std::getline(ss, itemId, ',');
            std::getline(ss, ratingStr, ',');
            
            if (!userId.empty() && !itemId.empty() && !ratingStr.empty()) {
                try {
                    double rating = std::stod(ratingStr);
                    addUserInteraction(userId, itemId, rating);
                    count++;
                } catch (...) {}
            }
        }
        
        file.close();
        std::cout << "Loaded " << count << " user interactions from " << filename << "\n";
    }
    
    // Get statistics
    const Statistics& getStatistics() const { return stats; }
    const Config& getConfig() const { return config; }
    const Graph& getGraph() const { return graph; }
};

#endif // RECOMMENDATION_ENGINE_HPP
