#!/bin/bash
# build.sh - Build script for Graph Recommendation System

set -e

echo "================================================"
echo "Graph-Based Recommendation System - Build Script"
echo "================================================"
echo ""

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check for C++ compiler
if ! command -v g++ &> /dev/null; then
    echo -e "${RED}Error: g++ compiler not found${NC}"
    exit 1
fi

# Clean previous builds
echo -e "${YELLOW}Cleaning previous builds...${NC}"
rm -f recommendation_demo csv_example

# Build main demo
echo -e "${YELLOW}Building main demo...${NC}"
g++ -std=c++17 -O3 -Wall -Wextra -o recommendation_demo main.cpp
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ Main demo built successfully${NC}"
else
    echo -e "${RED}✗ Main demo build failed${NC}"
    exit 1
fi

# Build CSV example
echo -e "${YELLOW}Building CSV example...${NC}"
g++ -std=c++17 -O3 -Wall -Wextra -o csv_example csv_loader_example.cpp
if [ $? -eq 0 ]; then
    echo -e "${GREEN}✓ CSV example built successfully${NC}"
else
    echo -e "${RED}✗ CSV example build failed${NC}"
    exit 1
fi

echo ""
echo -e "${GREEN}================================================${NC}"
echo -e "${GREEN}Build completed successfully!${NC}"
echo -e "${GREEN}================================================${NC}"
echo ""
echo "Available executables:"
echo "  1. ./recommendation_demo  - Main demo with movies, products, and metrics"
echo "  2. ./csv_example          - CSV data loading example"
echo ""
echo "Run with: ./recommendation_demo"
echo ""