#include <iostream>
using namespace std;
int grid[9][9] = {
    {3,0,6,5,0,8,4,0,0},
    {5,2,0,0,0,0,0,0,0},
    {0,8,7,0,0,0,0,3,1},
    {0,0,3,0,1,0,0,8,0},
    {9,0,0,8,6,3,0,0,5},
    {0,5,0,0,9,0,6,0,0},
    {1,3,0,0,0,0,2,5,0},
    {0,0,0,0,0,0,0,7,4},
    {0,0,5,2,0,6,3,0,0}
};
bool isSafe(int row, int col, int num) {
    for(int i = 0; i < 9; i++) {
        if(grid[row][i] == num || grid[i][col] == num)
            return false;
    }
    int sr = row - row % 3;
    int sc = col - col % 3;
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            if(grid[sr + i][sc + j] == num)
                return false;

    return true;
}
bool solve() {
    for(int row = 0; row < 9; row++) {
        for(int col = 0; col < 9; col++) {

            if(grid[row][col] == 0) {

                for(int num = 1; num <= 9; num++) {

                    if(isSafe(row, col, num)) {
                        grid[row][col] = num;

                        if(solve())
                            return true;

                        grid[row][col] = 0; // backtrack
                    }
                }

                return false;
            }
        }
    }
    return true;
}
void print() {
    for(int i = 0; i < 9; i++) {
        for(int j = 0; j < 9; j++)
            cout << grid[i][j] << " ";
        cout << endl;
    }
}
int main() {
    if(solve()) {
        cout << "Solved Sudoku:\n";
        print();
    } else {
        cout << "No solution!";
    }
    return 0;
}
