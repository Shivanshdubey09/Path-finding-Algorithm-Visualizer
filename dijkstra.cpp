#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

struct Node {
    int row, col;
    bool isWall;
    bool isStart;
    bool isEnd;
    bool visited;
    int distance;
    Node* previous;
    
    Node(int r, int c) : row(r), col(c), isWall(false), isStart(false), 
                         isEnd(false), visited(false), distance(INT_MAX), previous(nullptr) {}
};

// Comparator for priority queue (min-heap based on distance)
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->distance > b->distance;
    }
};

class Dijkstra {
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
    
public:
    Dijkstra(int rows, int cols) : ROWS(rows), COLS(cols) {
        // Initialize grid
        grid.resize(ROWS);
        for (int i = 0; i < ROWS; i++) {
            grid[i].resize(COLS);
            for (int j = 0; j < COLS; j++) {
                grid[i][j] = new Node(i, j);
            }
        }
    }
    
    ~Dijkstra() {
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
    
    vector<Node*> runDijkstra(int startRow, int startCol, int endRow, int endCol) {
        cout << "🔍 Running Dijkstra's Algorithm..." << endl;
        
        vector<Node*> visitedInOrder;
        priority_queue<Node*, vector<Node*>, Compare> pq;
        
        Node* startNode = grid[startRow][startCol];
        Node* endNode = grid[endRow][endCol];
        
        startNode->distance = 0;
        
        // Add all nodes to priority queue
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                pq.push(grid[i][j]);
            }
        }
        
        while (!pq.empty()) {
            Node* currentNode = pq.top();
            pq.pop();
            
            if (currentNode->isWall) continue;
            if (currentNode->distance == INT_MAX) break;
            
            currentNode->visited = true;
            visitedInOrder.push_back(currentNode);
            
            if (currentNode == endNode) break;
            
            vector<Node*> neighbors = getNeighbors(currentNode);
            for (Node* neighbor : neighbors) {
                if (!neighbor->visited && !neighbor->isWall) {
                    int newDistance = currentNode->distance + 1;
                    if (newDistance < neighbor->distance) {
                        neighbor->distance = newDistance;
                        neighbor->previous = currentNode;
                    }
                }
            }
        }
        
        bool pathFound = endNode->visited;
        cout << (pathFound ? "✅ Dijkstra complete! " : "❌ Dijkstra complete! No path found. ")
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
                grid[i][j]->previous = nullptr;
            }
        }
    }
};

// Example usage
int main() {
    cout << "📜 Dijkstra's Algorithm in C++" << endl;
    
    Dijkstra dijkstra(10, 10);
    
    // Set start and end points
    dijkstra.setStart(2, 2);
    dijkstra.setEnd(7, 7);
    
    // Add some walls
    dijkstra.setWall(3, 3, true);
    dijkstra.setWall(3, 4, true);
    dijkstra.setWall(4, 3, true);
    
    // Run Dijkstra
    vector<Node*> visited = dijkstra.runDijkstra(2, 2, 7, 7);
    vector<Node*> path = dijkstra.getPath(7, 7);
    
    cout << "Path length: " << path.size() << endl;
    cout << "Nodes visited: " << visited.size() << endl;
    
    dijkstra.printGrid();
    
    return 0;
}
