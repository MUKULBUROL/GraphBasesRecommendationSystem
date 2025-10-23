// csv_loader_example.cpp - Example with CSV data loading
#include "RecommendationEngine.hpp"
#include <iostream>

void createSampleCSVFiles() {
    // Create sample movies.csv
    std::ofstream moviesFile("movies.csv");
    moviesFile << "movie_id,movie_name\n";
    moviesFile << "1,The Shawshank Redemption\n";
    moviesFile << "2,The Godfather\n";
    moviesFile << "3,The Dark Knight\n";
    moviesFile << "4,Pulp Fiction\n";
    moviesFile << "5,Forrest Gump\n";
    moviesFile << "6,Inception\n";
    moviesFile << "7,Fight Club\n";
    moviesFile << "8,The Matrix\n";
    moviesFile << "9,Goodfellas\n";
    moviesFile << "10,The Silence of the Lambs\n";
    moviesFile.close();
    
    // Create sample ratings.csv
    std::ofstream ratingsFile("ratings.csv");
    ratingsFile << "user_id,movie_id,rating\n";
    ratingsFile << "user1,1,5.0\n";
    ratingsFile << "user1,2,4.5\n";
    ratingsFile << "user1,3,5.0\n";
    ratingsFile << "user2,1,4.0\n";
    ratingsFile << "user2,4,5.0\n";
    ratingsFile << "user2,5,4.5\n";
    ratingsFile << "user3,6,5.0\n";
    ratingsFile << "user3,7,4.5\n";
    ratingsFile << "user3,8,5.0\n";
    ratingsFile << "user4,1,5.0\n";
    ratingsFile << "user4,6,4.5\n";
    ratingsFile << "user4,8,4.0\n";
    ratingsFile << "user5,2,5.0\n";
    ratingsFile << "user5,9,4.5\n";
    ratingsFile << "user5,10,4.0\n";
    ratingsFile.close();
    
    std::cout << "✓ Sample CSV files created\n\n";
}

int main() {
    try {
        std::cout << "\n=== CSV Data Loading Example ===\n\n";
        
        // Create sample files
        createSampleCSVFiles();
        
        // Initialize engine
        RecommendationEngine engine;
        engine.setSimilarityMetric(std::make_unique<CosineSimilarity>());
        
        Config config;
        config.decayFactor = 0.85;
        config.minSimilarityThreshold = 0.3;
        engine.setConfiguration(config);
        
        // Load data from CSV
        std::cout << "Loading data from CSV files...\n";
        engine.loadFromCSV("movies.csv");
        engine.loadInteractionsFromCSV("ratings.csv");
        
        // Build similarity graph
        std::cout << "\nBuilding similarity graph...\n";
        engine.buildSimilarityGraph(0.2);
        
        // Get recommendations for user1
        std::cout << "\n=== Recommendations for user1 ===\n";
        std::vector<ItemID> user1Liked = {"1", "2", "3"};
        auto recs = engine.recommend("user1", user1Liked, 5, 0.2);
        
        std::cout << "\nTop " << recs.size() << " recommendations:\n";
        for (size_t i = 0; i < recs.size(); ++i) {
            std::cout << (i+1) << ". " << recs[i].itemName 
                      << " (Score: " << std::fixed << std::setprecision(4) 
                      << recs[i].score << ")\n";
        }
        
        // Display statistics
        std::cout << "\n";
        engine.getStatistics().print();
        
        // Clean up
        std::remove("movies.csv");
        std::remove("ratings.csv");
        
        std::cout << "\n✓ CSV files cleaned up\n";
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}