#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;

// Structure for a node
struct Node {
    int x, y;
    int g, h, f;
    Node* parent;

    Node(int x, int y, int g, int h, Node* parent) {
        this->x = x;
        this->y = y;
        this->g = g;
        this->h = h;
        this->f = g + h;
        this->parent = parent;
    }
};

// Comparator for priority queue
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->f > b->f;
    }
};

// Heuristic function (Manhattan distance)
int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Check valid cell
bool isValid(int x, int y, int n, int m, vector<vector<int>>& grid) {
    return (x >= 0 && y >= 0 && x < n && y < m && grid[x][y] == 0);
}

// Print path
void printPath(Node* node) {
    if (node == NULL) return;
    printPath(node->parent);
    cout << "(" << node->x << "," << node->y << ") ";
}

// A* Algorithm
void AStar(vector<vector<int>>& grid, pair<int,int> start, pair<int,int> goal) {
    int n = grid.size();
    int m = grid[0].size();

    priority_queue<Node*, vector<Node*>, Compare> openList;
    vector<vector<bool>> closed(n, vector<bool>(m, false));

    Node* startNode = new Node(start.first, start.second, 0,
                               heuristic(start.first, start.second, goal.first, goal.second),
                               NULL);

    openList.push(startNode);

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!openList.empty()) {
        Node* current = openList.top();
        openList.pop();

        int x = current->x;
        int y = current->y;

        if (closed[x][y]) continue;
        closed[x][y] = true;

        // Goal reached
        if (x == goal.first && y == goal.second) {
            cout << "Path found:\n";
            printPath(current);
            return;
        }

        // Explore neighbors
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (isValid(nx, ny, n, m, grid) && !closed[nx][ny]) {
                int g = current->g + 1;
                int h = heuristic(nx, ny, goal.first, goal.second);

                Node* neighbor = new Node(nx, ny, g, h, current);
                openList.push(neighbor);
            }
        }
    }

    cout << "No path found\n";
}

int main() {
    // 0 = free, 1 = obstacle
    vector<vector<int>> grid = {
        {0, 0, 0, 0},
        {1, 1, 0, 1},
        {0, 0, 0, 0},
        {0, 1, 1, 0}
    };

    pair<int,int> start = {0, 0};
    pair<int,int> goal = {3, 3};

    AStar(grid, start, goal);

    return 0;
}