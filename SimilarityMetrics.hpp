// SimilarityMetrics.hpp - Similarity calculation strategies
#ifndef SIMILARITY_METRICS_HPP
#define SIMILARITY_METRICS_HPP

#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_set>
#include <memory>

// Base similarity metric interface
class SimilarityMetric {
public:
    virtual ~SimilarityMetric() = default;
    virtual double calculate(const std::vector<double>& vec1, 
                            const std::vector<double>& vec2) const = 0;
    virtual std::string getName() const = 0;
};

// Cosine Similarity
class CosineSimilarity : public SimilarityMetric {
public:
    double calculate(const std::vector<double>& vec1, 
                    const std::vector<double>& vec2) const override {
        if (vec1.size() != vec2.size() || vec1.empty()) return 0.0;
        
        double dotProduct = 0.0;
        double norm1 = 0.0;
        double norm2 = 0.0;
        
        for (size_t i = 0; i < vec1.size(); ++i) {
            dotProduct += vec1[i] * vec2[i];
            norm1 += vec1[i] * vec1[i];
            norm2 += vec2[i] * vec2[i];
        }
        
        if (norm1 == 0.0 || norm2 == 0.0) return 0.0;
        
        return dotProduct / (std::sqrt(norm1) * std::sqrt(norm2));
    }
    
    std::string getName() const override { return "Cosine"; }
};

// Jaccard Similarity (for sets)
class JaccardSimilarity : public SimilarityMetric {
public:
    double calculate(const std::vector<double>& vec1, 
                    const std::vector<double>& vec2) const override {
        if (vec1.size() != vec2.size() || vec1.empty()) return 0.0;
        
        size_t intersection = 0;
        size_t unionSize = 0;
        
        for (size_t i = 0; i < vec1.size(); ++i) {
            bool in1 = (vec1[i] > 0.5);
            bool in2 = (vec2[i] > 0.5);
            
            if (in1 && in2) intersection++;
            if (in1 || in2) unionSize++;
        }
        
        return (unionSize > 0) ? static_cast<double>(intersection) / unionSize : 0.0;
    }
    
    std::string getName() const override { return "Jaccard"; }
};

// Pearson Correlation
class PearsonSimilarity : public SimilarityMetric {
public:
    double calculate(const std::vector<double>& vec1, 
                    const std::vector<double>& vec2) const override {
        if (vec1.size() != vec2.size() || vec1.empty()) return 0.0;
        
        double mean1 = 0.0, mean2 = 0.0;
        for (size_t i = 0; i < vec1.size(); ++i) {
            mean1 += vec1[i];
            mean2 += vec2[i];
        }
        mean1 /= vec1.size();
        mean2 /= vec2.size();
        
        double covariance = 0.0;
        double variance1 = 0.0;
        double variance2 = 0.0;
        
        for (size_t i = 0; i < vec1.size(); ++i) {
            double diff1 = vec1[i] - mean1;
            double diff2 = vec2[i] - mean2;
            covariance += diff1 * diff2;
            variance1 += diff1 * diff1;
            variance2 += diff2 * diff2;
        }
        
        if (variance1 == 0.0 || variance2 == 0.0) return 0.0;
        
        return covariance / (std::sqrt(variance1) * std::sqrt(variance2));
    }
    
    std::string getName() const override { return "Pearson"; }
};

// Euclidean Distance (normalized)
class EuclideanSimilarity : public SimilarityMetric {
public:
    double calculate(const std::vector<double>& vec1, 
                    const std::vector<double>& vec2) const override {
        if (vec1.size() != vec2.size() || vec1.empty()) return 0.0;
        
        double distance = 0.0;
        for (size_t i = 0; i < vec1.size(); ++i) {
            double diff = vec1[i] - vec2[i];
            distance += diff * diff;
        }
        
        // Normalize to [0, 1] similarity
        return 1.0 / (1.0 + std::sqrt(distance));
    }
    
    std::string getName() const override { return "Euclidean"; }
};

#endif // SIMILARITY_METRICS_HPP
