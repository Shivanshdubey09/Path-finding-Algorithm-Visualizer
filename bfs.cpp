#include <iostream>
#include <vector>
#include <queue>
#include <climits>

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

class BFS {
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
    BFS(int rows, int cols) : ROWS(rows), COLS(cols) {
        // Initialize grid
        grid.resize(ROWS);
        for (int i = 0; i < ROWS; i++) {
            grid[i].resize(COLS);
            for (int j = 0; j < COLS; j++) {
                grid[i][j] = new Node(i, j);
            }
        }
    }
    
    ~BFS() {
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
    
    vector<Node*> runBFS(int startRow, int startCol, int endRow, int endCol) {
        cout << "🔍 Running BFS Algorithm..." << endl;
        
        vector<Node*> visitedInOrder;
        queue<Node*> q;
        
        Node* startNode = grid[startRow][startCol];
        Node* endNode = grid[endRow][endCol];
        
        startNode->visited = true;
        startNode->distance = 0;
        q.push(startNode);
        
        while (!q.empty()) {
            Node* currentNode = q.front();
            q.pop();
            visitedInOrder.push_back(currentNode);
            
            if (currentNode == endNode) {
                cout << "🎯 Found target!" << endl;
                break;
            }
            
            vector<Node*> neighbors = getNeighbors(currentNode);
            for (Node* neighbor : neighbors) {
                if (neighbor->visited || neighbor->isWall) {
                    continue;
                }
                
                neighbor->visited = true;
                neighbor->distance = currentNode->distance + 1;
                neighbor->previous = currentNode;
                q.push(neighbor);
            }
        }
        
        bool pathFound = endNode->visited;
        cout << (pathFound ? "✅ BFS complete! " : "❌ BFS complete! No path found. ")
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
    cout << "📜 BFS Algorithm in C++" << endl;
    
    BFS bfs(10, 10);
    
    // Set start and end points
    bfs.setStart(2, 2);
    bfs.setEnd(7, 7);
    
    // Add some walls
    bfs.setWall(3, 3, true);
    bfs.setWall(3, 4, true);
    bfs.setWall(4, 3, true);
    
    // Run BFS
    vector<Node*> visited = bfs.runBFS(2, 2, 7, 7);
    vector<Node*> path = bfs.getPath(7, 7);
    
    cout << "Path length: " << path.size() << endl;
    cout << "Nodes visited: " << visited.size() << endl;
    
    bfs.printGrid();
    
    return 0;
}
