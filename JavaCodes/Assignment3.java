package JavaCodes;
import java.util.Scanner;

public class Assignment3 {

    static int[][] board;

    static int tromino(int size, int topRow, int leftCol,
                       int blackRow, int blackCol,
                       int nextTile) {

        // Base case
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

        int[][] centers = {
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

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        System.out.print("Enter n (grid size 2^n): ");
        int n = sc.nextInt();

        int size = 1 << n;
        board = new int[size][size];

        System.out.print("Enter black cell row: ");
        int blackRow = sc.nextInt();

        System.out.print("Enter black cell column: ");
        int blackCol = sc.nextInt();

        board[blackRow][blackCol] = -1;

        tromino(size, 0, 0, blackRow, blackCol, 1);

        System.out.println("\nTiled Board:");
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                System.out.printf("%5d", board[i][j]);
            }
            System.out.println();
        }

        sc.close();
    }
}