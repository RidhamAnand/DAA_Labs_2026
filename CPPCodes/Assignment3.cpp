#include <iostream>
#include <vector>
#include <iomanip>

std::vector<std::vector<int>> board;

// Tromino tiling function
int tromino(int size, int topRow, int leftCol,
            int blackRow, int blackCol,
            int nextTile) {

    // Base case: 2x2 board
    if (size == 2) {
        for (int i = topRow; i < topRow + 2; i++) {
            for (int j = leftCol; j < leftCol + 2; j++) {
                if (i != blackRow || j != blackCol) {
                    board[i][j] = nextTile;
                }
            }
        }
        return nextTile + 1;
    }

    int mid = size / 2;
    int currentTile = nextTile++;

    int centers[4][2] = {
        {topRow + mid - 1, leftCol + mid - 1}, // Q1
        {topRow + mid - 1, leftCol + mid},     // Q2
        {topRow + mid,     leftCol + mid - 1}, // Q3
        {topRow + mid,     leftCol + mid}      // Q4
    };

    int quad;
    if (blackRow < topRow + mid) {
        quad = (blackCol < leftCol + mid) ? 0 : 1;
    } else {
        quad = (blackCol < leftCol + mid) ? 2 : 3;
    }

    for (int i = 0; i < 4; i++) {
        if (i != quad) {
            board[centers[i][0]][centers[i][1]] = currentTile;
        }
    }

    for (int i = 0; i < 4; i++) {
        int newTopRow = topRow + (i / 2) * mid;
        int newLeftCol = leftCol + (i % 2) * mid;

        int newBlackRow = (i == quad) ? blackRow : centers[i][0];
        int newBlackCol = (i == quad) ? blackCol : centers[i][1];

        nextTile = tromino(mid, newTopRow, newLeftCol,
                           newBlackRow, newBlackCol,
                           nextTile);
    }

    return nextTile;
}

int main() {
    int n;
    std::cout << "Enter n (grid size 2^n): ";
    std::cin >> n;

    int size = 1 << n;
    board.assign(size, std::vector<int>(size, 0));

    int blackRow, blackCol;
    std::cout << "Enter black cell row: ";
    std::cin >> blackRow;
    std::cout << "Enter black cell column: ";
    std::cin >> blackCol;

    board[blackRow][blackCol] = -1;

    tromino(size, 0, 0, blackRow, blackCol, 1);

    std::cout << "\nTiled Board:\n";
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            std::cout << std::setw(5) << board[i][j];
        }
        std::cout << "\n";
    }

    return 0;
}