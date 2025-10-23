⚡ Quick Start Guide
30-Second Setup
Copy# Clone or download the project
cd graph-recommendation-system

# Build everything
./build.sh

# Run demo
./recommendation_demo
5-Minute Integration
Step 1: Copy Headers to Your Project
Copycp Graph.hpp SimilarityMetrics.hpp RecommendationEngine.hpp /path/to/your/project/
Step 2: Include in Your Code
Copy#include "RecommendationEngine.hpp"
Step 3: Basic Usage
Copyint main() {
    // Create engine
    RecommendationEngine engine;
    
    // Add items
    engine.addItem("item1", "Cool Product");
    engine.addItem("item2", "Another Product");
    
    // Add user behavior
    engine.addUserInteraction("user1", "item1", 5.0);
    
    // Build graph
    engine.buildSimilarityGraph(0.5);
    
    // Get recommendations
    auto recs = engine.recommend("user1", {"item1"}, 10);
    
    // Display results
    for (const auto& rec : recs) {
        std::cout << rec.itemName << "\n";
    }
    
    return 0;
}
Step 4: Compile
Copyg++ -std=c++17 -O3 your_app.cpp -o your_app
Complete Examples
Example 1: Movie Recommendations (5 lines)
CopyRecommendationEngine engine;
engine.addItem("M1", "The Matrix", {{"action", 1.0}, {"scifi", 1.0}});
engine.addItem("M2", "Inception", {{"scifi", 1.0}, {"thriller", 0.9}});
engine.buildSimilarityGraph(0.5);
auto recs = engine.recommend("user1", {"M1"}, 10);
Example 2: E-Commerce (with CSV)
CopyRecommendationEngine engine;
engine.loadFromCSV("products.csv");
engine.loadInteractionsFromCSV("purchases.csv");
engine.buildSimilarityGraph(0.4);
auto recs = engine.recommend("customer123", {"P001", "P005"}, 5);
Example 3: Custom Similarity
Copyclass MySimilarity : public SimilarityMetric {
    double calculate(const std::vector<double>& v1, 
                    const std::vector<double>& v2) const override {
        // Your logic here
        return score;
    }
    std::string getName() const override { return "My Metric"; }
};

RecommendationEngine engine;
engine.setSimilarityMetric(std::make_unique<MySimilarity>());
Configuration Cheat Sheet
CopyConfig config;
config.decayFactor = 0.85;           // Higher = more diverse (0.5-0.95)
config.maxTraversalDepth = 3;        // Deeper = more items (2-5)
config.minSimilarityThreshold = 0.5; // Higher = stricter (0.3-0.7)
config.enableCaching = true;         // Enable for speed
engine.setConfiguration(config);
Similarity Metrics Cheat Sheet
Metric	Use Case	Code
Cosine	Feature vectors	std::make_unique<CosineSimilarity>()
Jaccard	Binary/set data	std::make_unique<JaccardSimilarity>()
Pearson	Ratings/correlations	std::make_unique<PearsonSimilarity>()
Euclidean	Numerical features	std::make_unique<EuclideanSimilarity>()
Troubleshooting
Compiler Errors
Copy# Ensure C++17
g++ -std=c++17 ...

# Check compiler version
g++ --version  # Need GCC 7+ or Clang 5+
No Recommendations?
Lower minSimilarityThreshold (try 0.3)
Increase maxTraversalDepth (try 4)
Check if items have properties or interactions
Slow Performance?
Enable caching: config.enableCaching = true
Reduce graph size: increase buildSimilarityGraph(threshold)
Lower maxTraversalDepth
File Summary
File	Purpose	Required?
Graph.hpp	Core graph structure	✅ Yes
SimilarityMetrics.hpp	Similarity algorithms	✅ Yes
RecommendationEngine.hpp	Main engine	✅ Yes
main.cpp	Demo application	⚪ No
csv_loader_example.cpp	CSV example	⚪ No
Minimum Integration: Just 3 header files!

Next Steps
✅ Read README.md for detailed documentation
✅ Run ./recommendation_demo to see examples
✅ Modify main.cpp to test your data
✅ Integrate headers into your project
✅ Customize similarity metrics as needed
Support
Check README.md for full API reference
See inline code comments for details
Review examples in main.cpp and csv_loader_example.cpp
Ready to build amazing recommendations? Let's go! 🚀