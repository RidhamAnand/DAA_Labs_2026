package JavaCodes;
import java.util.Random;

public class Assignment1 {

    static Random rand = new Random();

    public static void main(String[] args) {

        for (int n = 20; n < 1_000_000; n = n * 2) {
            generateAndCalculateMax(n);
            generateAndCalculateDerangement(n);
            System.out.println("------------------------------------");
        }
    }

    static void generateAndCalculateMax(int n) {

        long totalCounts = 0;
        int numberOfPermutations = 100000;

        for (int k = 1; k <= numberOfPermutations; k++) {

            int[] arr = new int[n];

            for (int i = 0; i < n; i++) {
                arr[i] = i + 1;
            }

            shuffle(arr);
            totalCounts += countMax(arr);
        }

        double avg = (double) totalCounts / numberOfPermutations;
        double lnN = Math.log(n);

        System.out.printf(
                "Size = %d | Avg = %.6f | ln(n) = %.6f%n",
                n, avg, lnN
        );
    }

    static void generateAndCalculateDerangement(int n) {

        long totalCount = 0;
        int numberOfPermutations = 100000;

        for (int k = 1; k <= numberOfPermutations; k++) {

            int[] arr = new int[n];

            for (int i = 0; i < n; i++) {
                arr[i] = i + 1;
            }

            shuffle(arr);
            totalCount += countIfSpecial(arr);
        }

        double prob = (double) totalCount / numberOfPermutations;
        double val = 1 / Math.E;

        System.out.printf(
                "Size = %d | Prob = %.6f | 1/e = %.6f%n",
                n, prob, val
        );
    }

    static void shuffle(int[] arr) {
        for (int i = arr.length - 1; i > 0; i--) {
            int j = rand.nextInt(i + 1);
            swap(arr, i, j);
        }
    }

    static void swap(int[] arr, int i, int j) {
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    static int countMax(int[] arr) {

        int max = Integer.MIN_VALUE;
        int counts = 0;

        for (int value : arr) {
            if (value > max) {
                counts++;
                max = value;
            }
        }

        return counts;
    }

    static int countIfSpecial(int[] arr) {

        for (int i = 0; i < arr.length; i++) {
            if (arr[i] == i + 1)
                return 0;
        }

        return 1;
    }
}