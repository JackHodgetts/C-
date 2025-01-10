#include "AStarSearch.h"
#include <queue>
#include <algorithm>
#include <cfloat> 

// Validates if a position is within bounds and not blocked by an obstacle
bool isValid(const TiledMap& tilemap, float x, float y) {
    if (x < 0 || y < 0 || x >= tilemap.getWidth() || y >= tilemap.getHeight()) {
        return false;
    }

    return tilemap.isWalkable(x, y);
}

// Checks if the position is the destination
bool isDestination(float x, float y, Node destination) {
    return (std::fabs(x - destination.x) < 0.1f && std::fabs(y - destination.y) < 0.1f);
}

// Calculates heuristic cost using Euclidean distance
float calculateH(float x, float y, Node destination) {
    return std::sqrt((x - destination.x) * (x - destination.x) +
        (y - destination.y) * (y - destination.y));
}

// Line of sight check using Bresenham's Line Algorithm
bool hasLineOfSight(const TiledMap& tilemap, float x1, float y1, float x2, float y2) {
    float dx = std::fabs(x2 - x1);
    float dy = std::fabs(y2 - y1);
    float sx = (x1 < x2) ? 1 : -1;
    float sy = (y1 < y2) ? 1 : -1;
    float err = dx - dy;

    while (true) {
        if (!isValid(tilemap, x1, y1)) return false;
        if (std::fabs(x1 - x2) < 0.1f && std::fabs(y1 - y2) < 0.1f) return true;

        float e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Traces the path back to the start node
std::vector<Node> makePath(const std::vector<Node>& nodes, Node destination) {
    std::vector<Node> path;
    Node current = destination;

    while (!(std::fabs(current.x - current.parentX) < 0.1f &&
        std::fabs(current.y - current.parentY) < 0.1f)) {
        path.push_back(current);
        auto it = std::find_if(nodes.begin(), nodes.end(), [&](const Node& node) {
            return std::fabs(node.x - current.parentX) < 0.1f &&
                std::fabs(node.y - current.parentY) < 0.1f;
            });
        if (it != nodes.end()) current = *it;
    }

    path.push_back(current);
    std::reverse(path.begin(), path.end());
    return path;
}

// A* algorithm implementation
std::vector<Node> aStar(const TiledMap& tilemap, const Node& start, const Node& destination) {
    if (!isValid(tilemap, destination.x, destination.y)) return {};
    if (isDestination(start.x, start.y, destination)) return {};

    std::vector<Node> openList;
    std::vector<Node> closedList;

    Node startNode = start;
    startNode.gCost = 0.0f;
    startNode.hCost = calculateH(start.x, start.y, destination);
    startNode.fCost = startNode.gCost + startNode.hCost;

    openList.push_back(startNode);

    while (!openList.empty()) {
        auto currentIt = std::min_element(openList.begin(), openList.end(), [](const Node& a, const Node& b) {
            return a.fCost < b.fCost;
        });

        Node current = *currentIt;
        openList.erase(currentIt);
        closedList.push_back(current);

        std::cout << "Checking node (" << current.x << ", " << current.y << ")\n";

        if (isDestination(current.x, current.y, destination)) {
            return makePath(closedList, destination);
        }

        for (float dx = -1.0f; dx <= 1.0f; dx += 1.0f) {
            for (float dy = -1.0f; dy <= 1.0f; dy += 1.0f) {
                if (dx == 0 && dy == 0) continue;

                float newX = current.x + dx;
                float newY = current.y + dy;

                if (isValid(tilemap, newX, newY) && !std::any_of(closedList.begin(), closedList.end(), [&](const Node& node) {
                    return std::fabs(node.x - newX) < 0.1f && std::fabs(node.y - newY) < 0.1f;
                    })) {
                    float gNew = current.gCost + std::sqrt(dx * dx + dy * dy);
                    float hNew = calculateH(newX, newY, destination);
                    float fNew = gNew + hNew;

                    auto openNodeIt = std::find_if(openList.begin(), openList.end(), [&](const Node& node) {
                        return std::fabs(node.x - newX) < 0.1f && std::fabs(node.y - newY) < 0.1f;
                    });

                    if (openNodeIt == openList.end() || openNodeIt->fCost > fNew) {
                        openList.push_back({ newX, newY, current.x, current.y, gNew, hNew, fNew });
                    }
                }
            }
        }
    }

    return {}; // No path found
}