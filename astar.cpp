#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <cmath>
#include <algorithm>

using namespace std;

struct Node {
    int row, col;
    bool isWall;
    bool isStart;
    bool isEnd;
    bool visited;
    int distance;
    int heuristic;
    int fScore;
    Node* previous;
    
    Node(int r, int c) : row(r), col(c), isWall(false), isStart(false), 
                         isEnd(false), visited(false), distance(INT_MAX), 
                         heuristic(0), fScore(INT_MAX), previous(nullptr) {}
};

// Comparator for priority queue (min-heap based on fScore)
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->fScore > b->fScore;
    }
};

class AStar {
private:
    vector<vector<Node*>> grid;
    int ROWS, COLS;
    
    vector<Node*> getNeighbors(Node* node) {
        vector<Node*> neighbors;
        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        
        for (int i = 0; i < 4; i++) {
            int newRow = node->row + directions[i][0];
            int newCol = node->col + directions[i][1];
            
            if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS) {
                neighbors.push_back(grid[newRow][newCol]);
            }
        }
        return neighbors;
    }
    
    int manhattanDistance(Node* a, Node* b) {
        return abs(a->row - b->row) + abs(a->col - b->col);
    }
    
public:
    AStar(int rows, int cols) : ROWS(rows), COLS(cols) {
        // Initialize grid
        grid.resize(ROWS);
        for (int i = 0; i < ROWS; i++) {
            grid[i].resize(COLS);
            for (int j = 0; j < COLS; j++) {
                grid[i][j] = new Node(i, j);
            }
        }
    }
    
    ~AStar() {
        // Clean up memory
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                delete grid[i][j];
            }
        }
    }
    
    void setWall(int row, int col, bool isWall) {
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            grid[row][col]->isWall = isWall;
        }
    }
    
    void setStart(int row, int col) {
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            grid[row][col]->isStart = true;
        }
    }
    
    void setEnd(int row, int col) {
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            grid[row][col]->isEnd = true;
        }
    }
    
    vector<Node*> runAStar(int startRow, int startCol, int endRow, int endCol) {
        cout << "🔍 Running A* Algorithm..." << endl;
        
        vector<Node*> visitedInOrder;
        priority_queue<Node*, vector<Node*>, Compare> openSet;
        
        Node* startNode = grid[startRow][startCol];
        Node* endNode = grid[endRow][endCol];
        
        startNode->distance = 0;
        startNode->heuristic = manhattanDistance(startNode, endNode);
        startNode->fScore = startNode->distance + startNode->heuristic;
        
        openSet.push(startNode);
        
        while (!openSet.empty()) {
            Node* currentNode = openSet.top();
            openSet.pop();
            
            if (currentNode->isWall) continue;
            
            currentNode->visited = true;
            visitedInOrder.push_back(currentNode);
            
            if (currentNode == endNode) {
                cout << "🎯 Found target!" << endl;
                break;
            }
            
            vector<Node*> neighbors = getNeighbors(currentNode);
            for (Node* neighbor : neighbors) {
                if (neighbor->visited || neighbor->isWall) continue;
                
                int tentativeDistance = currentNode->distance + 1;
                
                if (tentativeDistance < neighbor->distance) {
                    neighbor->previous = currentNode;
                    neighbor->distance = tentativeDistance;
                    neighbor->heuristic = manhattanDistance(neighbor, endNode);
                    neighbor->fScore = neighbor->distance + neighbor->heuristic;
                    
                    openSet.push(neighbor);
                }
            }
        }
        
        bool pathFound = endNode->visited;
        cout << (pathFound ? "✅ A* complete! " : "❌ A* complete! No path found. ")
             << "Visited " << visitedInOrder.size() << " cells" << endl;
        
        return visitedInOrder;
    }
    
    vector<Node*> getPath(int endRow, int endCol) {
        vector<Node*> path;
        Node* currentNode = grid[endRow][endCol];
        
        while (currentNode != nullptr) {
            path.insert(path.begin(), currentNode);
            currentNode = currentNode->previous;
        }
        
        return path;
    }
    
    void printGrid() {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (grid[i][j]->isStart) cout << "S ";
                else if (grid[i][j]->isEnd) cout << "E ";
                else if (grid[i][j]->isWall) cout << "█ ";
                else if (grid[i][j]->visited) cout << "· ";
                else cout << "  ";
            }
            cout << endl;
        }
    }
    
    void reset() {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                grid[i][j]->visited = false;
                grid[i][j]->distance = INT_MAX;
                grid[i][j]->heuristic = 0;
                grid[i][j]->fScore = INT_MAX;
                grid[i][j]->previous = nullptr;
            }
        }
    }
};

// Example usage
int main() {
    cout << "📜 A* Algorithm in C++" << endl;
    
    AStar astar(10, 10);
    
    // Set start and end points
    astar.setStart(2, 2);
    astar.setEnd(7, 7);
    
    // Add some walls
    astar.setWall(3, 3, true);
    astar.setWall(3, 4, true);
    astar.setWall(4, 3, true);
    
    // Run A*
    vector<Node*> visited = astar.runAStar(2, 2, 7, 7);
    vector<Node*> path = astar.getPath(7, 7);
    
    cout << "Path length: " << path.size() << endl;
    cout << "Nodes visited: " << visited.size() << endl;
    
    astar.printGrid();
    
    return 0;
}
