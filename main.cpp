// main.cpp - Movie Recommendation Demo Application
#include "RecommendationEngine.hpp"
#include <iostream>
#include <iomanip>
#include <chrono>

void printHeader(const std::string& title) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(60, '=') << "\n\n";
}

void printRecommendations(const std::vector<Recommendation>& recs) {
    if (recs.empty()) {
        std::cout << "No recommendations found.\n";
        return;
    }
    
    std::cout << std::left << std::setw(15) << "Item ID" 
              << std::setw(30) << "Item Name" 
              << std::setw(10) << "Score" << "\n";
    std::cout << std::string(60, '-') << "\n";
    
    for (const auto& rec : recs) {
        std::cout << std::left << std::setw(15) << rec.itemId
                  << std::setw(30) << rec.itemName
                  << std::fixed << std::setprecision(4) << rec.score << "\n";
    }
}

void demoMovieRecommendation() {
    printHeader("🎬 Movie Recommendation System Demo");
    
    RecommendationEngine engine;
    
    // Configure engine
    Config config;
    config.decayFactor = 0.85;
    config.maxTraversalDepth = 3;
    config.minSimilarityThreshold = 0.5;
    config.enableCaching = true;
    
    engine.setConfiguration(config);
    engine.setSimilarityMetric(std::make_unique<CosineSimilarity>());
    
    config.print();
    
    // Add movies with properties (genres as features)
    std::cout << "\n📽️  Adding movies to the system...\n";
    
    // Action movies
    engine.addItem("M001", "The Matrix", {{"action", 1.0}, {"scifi", 1.0}, {"thriller", 0.8}});
    engine.addItem("M002", "Die Hard", {{"action", 1.0}, {"thriller", 0.9}});
    engine.addItem("M003", "Mad Max", {{"action", 1.0}, {"scifi", 0.7}, {"adventure", 0.8}});
    
    // Sci-Fi movies
    engine.addItem("M004", "Inception", {{"scifi", 1.0}, {"thriller", 0.9}, {"drama", 0.6}});
    engine.addItem("M005", "Interstellar", {{"scifi", 1.0}, {"drama", 0.8}, {"adventure", 0.7}});
    engine.addItem("M006", "Blade Runner", {{"scifi", 1.0}, {"noir", 0.9}, {"thriller", 0.7}});
    
    // Drama movies
    engine.addItem("M007", "The Shawshank Redemption", {{"drama", 1.0}, {"crime", 0.5}});
    engine.addItem("M008", "Forrest Gump", {{"drama", 1.0}, {"romance", 0.6}, {"comedy", 0.4}});
    engine.addItem("M009", "The Godfather", {{"drama", 1.0}, {"crime", 0.9}, {"thriller", 0.5}});
    
    // Comedy movies
    engine.addItem("M010", "Superbad", {{"comedy", 1.0}, {"teen", 0.8}});
    engine.addItem("M011", "The Hangover", {{"comedy", 1.0}, {"adventure", 0.5}});
    engine.addItem("M012", "Groundhog Day", {{"comedy", 1.0}, {"romance", 0.6}, {"fantasy", 0.5}});
    
    // Horror movies
    engine.addItem("M013", "The Shining", {{"horror", 1.0}, {"thriller", 0.8}, {"psychological", 0.9}});
    engine.addItem("M014", "Get Out", {{"horror", 1.0}, {"thriller", 0.9}, {"social", 0.7}});
    engine.addItem("M015", "A Quiet Place", {{"horror", 1.0}, {"scifi", 0.6}, {"thriller", 0.8}});
    
    std::cout << "✓ Added " << engine.getGraph().getNodeCount() << " movies\n";
    
    // Simulate user interactions
    std::cout << "\n👤 Simulating user interactions...\n";
    
    // User 1 likes action and sci-fi
    engine.addUserInteraction("User1", "M001", 5.0);
    engine.addUserInteraction("User1", "M004", 4.5);
    engine.addUserInteraction("User1", "M005", 4.8);
    
    // User 2 likes drama
    engine.addUserInteraction("User2", "M007", 5.0);
    engine.addUserInteraction("User2", "M008", 4.5);
    engine.addUserInteraction("User2", "M009", 4.8);
    
    // User 3 likes comedy
    engine.addUserInteraction("User3", "M010", 4.0);
    engine.addUserInteraction("User3", "M011", 4.5);
    
    // User 4 mixed preferences
    engine.addUserInteraction("User4", "M001", 5.0);
    engine.addUserInteraction("User4", "M007", 4.5);
    engine.addUserInteraction("User4", "M013", 4.0);
    
    std::cout << "✓ Added user interaction history\n";
    
    // Build similarity graph
    std::cout << "\n🔗 Building similarity graph...\n";
    engine.buildSimilarityGraph(0.3);
    
    // Test recommendations for different users
    printHeader("Recommendations for User1 (Action + Sci-Fi Fan)");
    std::vector<ItemID> user1Liked = {"M001", "M004", "M005"};
    auto recs1 = engine.recommend("User1", user1Liked, 5, 0.3);
    printRecommendations(recs1);
    
    printHeader("Recommendations for User2 (Drama Fan)");
    std::vector<ItemID> user2Liked = {"M007", "M008", "M009"};
    auto recs2 = engine.recommend("User2", user2Liked, 5, 0.3);
    printRecommendations(recs2);
    
    printHeader("Recommendations for User3 (Comedy Fan)");
    std::vector<ItemID> user3Liked = {"M010", "M011"};
    auto recs3 = engine.recommend("User3", user3Liked, 5, 0.3);
    printRecommendations(recs3);
    
    printHeader("Recommendations for User4 (Mixed Preferences)");
    std::vector<ItemID> user4Liked = {"M001", "M007", "M013"};
    auto recs4 = engine.recommend("User4", user4Liked, 5, 0.3);
    printRecommendations(recs4);
    
    // Display statistics
    printHeader("System Statistics");
    engine.getStatistics().print();
}

void demoProductRecommendation() {
    printHeader("🛒 Product Recommendation System Demo");
    
    RecommendationEngine engine;
    engine.setSimilarityMetric(std::make_unique<JaccardSimilarity>());
    
    // Configure for products
    Config config;
    config.decayFactor = 0.9;
    config.maxTraversalDepth = 2;
    config.minSimilarityThreshold = 0.4;
    engine.setConfiguration(config);
    
    std::cout << "\n📦 Adding products...\n";
    
    // Electronics
    engine.addItem("P001", "iPhone 15", {{"electronics", 1.0}, {"phone", 1.0}, {"premium", 1.0}});
    engine.addItem("P002", "Samsung Galaxy S23", {{"electronics", 1.0}, {"phone", 1.0}, {"premium", 0.9}});
    engine.addItem("P003", "AirPods Pro", {{"electronics", 1.0}, {"audio", 1.0}, {"premium", 1.0}});
    engine.addItem("P004", "MacBook Pro", {{"electronics", 1.0}, {"computer", 1.0}, {"premium", 1.0}});
    
    // Home & Kitchen
    engine.addItem("P005", "Instant Pot", {{"kitchen", 1.0}, {"appliance", 1.0}, {"cooking", 1.0}});
    engine.addItem("P006", "Ninja Blender", {{"kitchen", 1.0}, {"appliance", 1.0}, {"health", 0.7}});
    engine.addItem("P007", "Coffee Maker", {{"kitchen", 1.0}, {"appliance", 1.0}, {"beverage", 1.0}});
    
    // Sports & Fitness
    engine.addItem("P008", "Yoga Mat", {{"fitness", 1.0}, {"sports", 0.8}, {"beginner", 1.0}});
    engine.addItem("P009", "Dumbbells Set", {{"fitness", 1.0}, {"strength", 1.0}, {"sports", 0.9}});
    engine.addItem("P010", "Running Shoes", {{"fitness", 1.0}, {"sports", 1.0}, {"outdoor", 0.8}});
    
    std::cout << "✓ Added " << engine.getGraph().getNodeCount() << " products\n";
    
    // Simulate shopping behavior
    std::cout << "\n🛍️  Simulating user purchases...\n";
    engine.addUserInteraction("Customer1", "P001", 5.0, "purchase");
    engine.addUserInteraction("Customer1", "P003", 5.0, "purchase");
    engine.addUserInteraction("Customer1", "P004", 4.0, "view");
    
    engine.addUserInteraction("Customer2", "P005", 5.0, "purchase");
    engine.addUserInteraction("Customer2", "P006", 4.5, "purchase");
    engine.addUserInteraction("Customer2", "P007", 4.0, "view");
    
    std::cout << "✓ Recorded customer interactions\n";
    
    // Build similarity graph
    engine.buildSimilarityGraph(0.2);
    
    // Recommendations
    printHeader("Recommendations for Customer1 (Tech Enthusiast)");
    auto recs1 = engine.recommend("Customer1", {"P001", "P003"}, 3, 0.3);
    printRecommendations(recs1);
    
    printHeader("Recommendations for Customer2 (Home Chef)");
    auto recs2 = engine.recommend("Customer2", {"P005", "P006"}, 3, 0.3);
    printRecommendations(recs2);
    
    engine.getStatistics().print();
}

void demoDifferentSimilarityMetrics() {
    printHeader("📊 Comparing Similarity Metrics");
    
    RecommendationEngine engine;
    
    // Add test items
    engine.addItem("I001", "Item A", {{"feature1", 1.0}, {"feature2", 0.8}, {"feature3", 0.3}});
    engine.addItem("I002", "Item B", {{"feature1", 0.9}, {"feature2", 0.7}, {"feature3", 0.4}});
    engine.addItem("I003", "Item C", {{"feature1", 0.2}, {"feature2", 1.0}, {"feature3", 0.9}});
    engine.addItem("I004", "Item D", {{"feature1", 0.3}, {"feature2", 0.2}, {"feature3", 1.0}});
    engine.addItem("I005", "Item E", {{"feature1", 0.95}, {"feature2", 0.75}, {"feature3", 0.35}});
    
    // Test with different metrics
    std::vector<std::unique_ptr<SimilarityMetric>> metrics;
    metrics.push_back(std::make_unique<CosineSimilarity>());
    metrics.push_back(std::make_unique<JaccardSimilarity>());
    metrics.push_back(std::make_unique<PearsonSimilarity>());
    metrics.push_back(std::make_unique<EuclideanSimilarity>());
    
    std::vector<ItemID> liked = {"I001"};
    
    for (auto& metric : metrics) {
        std::string metricName = metric->getName();
        engine.setSimilarityMetric(std::move(metric));
        engine.buildSimilarityGraph(0.1);
        
        std::cout << "\n--- Using " << metricName << " Similarity ---\n";
        auto recs = engine.recommend("TestUser", liked, 4, 0.1);
        printRecommendations(recs);
    }
}

int main() {
    try {
        std::cout << R"(
╔═══════════════════════════════════════════════════════════╗
║   Graph-Based Recommendation System                       ║
║   Built with C++ | Graph Algorithms | Multiple Strategies ║
╚═══════════════════════════════════════════════════════════╝
)";
        
        // Run all demos
        demoMovieRecommendation();
        demoProductRecommendation();
        demoDifferentSimilarityMetrics();
        
        printHeader("✅ All Demos Completed Successfully!");
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Error: " << e.what() << "\n";
        return 1;
    }
}