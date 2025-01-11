//#pragma once
//
//#include <vector>
//#include <cmath>
//#include <algorithm>
//#include <vector>
//#include <array>
//#include <stack>
//#include "TiledMap.h"
//
//// Node structure for non-tile-based movement
//struct Node {
//    float x, y;
//    float parentX, parentY;  
//    float gCost; 
//    float hCost; 
//    float fCost;
//};
//
//// Function declarations
//bool isValid(const TiledMap& tilemap, float x, float y);
//
//bool isDestination(float x, float y, Node destination);
//
//float calculateH(float x, float y, Node destination);
//
////bool hasLineOfSight(const TiledMap& tilemap, float x1, float y1, float x2, float y2);
//
//std::vector<Node> makePath(const std::vector<Node>& nodes, Node destination);
//
//std::vector<Node> aStar(const TiledMap& tu, const Node& start, const Node& destination);