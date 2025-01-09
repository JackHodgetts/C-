#pragma once

#include <vector>
#include <cmath>
#include "Map.cpp"

// Node structure for non-tile-based movement
struct Node {
    float x, y;              // Position
    float parentX, parentY;  // Parent node for path reconstruction
    float gCost;             // Cost from start to current node
    float hCost;             // Heuristic cost (distance to destination)
    float fCost;             // Total cost (gCost + hCost)
};

// Function declarations
bool isValid(const map& map, float x, float y);
bool isDestination(float x, float y, Node destination);
float calculateH(float x, float y, Node destination);
bool hasLineOfSight(const map& map, float x1, float y1, float x2, float y2);
std::vector<Node> makePath(const std::vector<Node>& nodes, Node destination);
std::vector<Node> aStar(const map& map, const Node& start, const Node& destination);
