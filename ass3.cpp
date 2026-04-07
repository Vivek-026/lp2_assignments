#include <iostream>
#include <vector>
using namespace std;

int N;

// Function to print solution
void printSolution(vector<vector<int>> &board) {
    cout << "\nSolution:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

// Check if safe (Branch & Bound)
bool isSafe(int row, int col,
            vector<bool> &cols,
            vector<bool> &diag1,
            vector<bool> &diag2) {

    if (cols[col] || diag1[row + col] || diag2[row - col + N - 1])
        return false;

    return true;
}

// Solve using Backtracking
bool solve(int row,
           vector<vector<int>> &board,
           vector<bool> &cols,
           vector<bool> &diag1,
           vector<bool> &diag2) {

    // All queens placed
    if (row == N) {
        printSolution(board);
        return true;
    }

    for (int col = 0; col < N; col++) {

        if (isSafe(row, col, cols, diag1, diag2)) {

            // Place queen
            board[row][col] = 1;
            cols[col] = diag1[row + col] = diag2[row - col + N - 1] = true;

            // Recur
            if (solve(row + 1, board, cols, diag1, diag2))
                return true;

            // Backtrack
            board[row][col] = 0;
            cols[col] = diag1[row + col] = diag2[row - col + N - 1] = false;
        }
    }

    return false;
}

int main() {
    cout << "Enter value of N: ";
    cin >> N;

    vector<vector<int>> board(N, vector<int>(N, 0));

    vector<bool> cols(N, false);
    vector<bool> diag1(2 * N - 1, false); // row+col
    vector<bool> diag2(2 * N - 1, false); // row-col

    if (!solve(0, board, cols, diag1, diag2)) {
        cout << "No solution exists";
    }

    return 0;
}