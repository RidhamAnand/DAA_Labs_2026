package JavaCodes;
import java.util.Arrays;

public class Assignment4 {

    static class Node {
        int data;
        Node next;

        Node(int data) {
            this.data = data;
            this.next = null;
        }
    }

    public static void main(String[] args) {

        int n = 5;

        int ansUsingRec = solveJosephus(n);
        int ansUsingBin = solveJosephusUsingBinary(n);
        int ansUsingArray = solveUsingArray(n);
        int ansUsingLinkedList = solveUsingCircularLinkedList(n);

        System.out.println("Recursive: " + ansUsingRec);
        System.out.println("Binary: " + ansUsingBin);
        System.out.println("Array: " + ansUsingArray);
        System.out.println("Circular Linked List: " + ansUsingLinkedList);
    }

    // 1️ Recursive Method
    private static int solveJosephus(int n) {
        if (n == 1) return 1;

        if (n % 2 == 0)
            return 2 * solveJosephus(n / 2) - 1;
        else
            return 2 * solveJosephus(n / 2) + 1;
    }

    // 2️ Binary / MSB Trick
    private static int solveJosephusUsingBinary(int n) {

        int msb = Integer.highestOneBit(n);

        int l = n - msb;

        return 2 * l + 1;
    }

    // 3️ Using Array Simulation
    private static int solveUsingArray(int n) {

        boolean[] alive = new boolean[n];

        Arrays.fill(alive, true);

        int remaining = n;
        int index = 0;

        while (remaining > 1) {

            if (alive[index]) {

                int next = (index + 1) % n;

                while (!alive[next])
                    next = (next + 1) % n;

                alive[next] = false;
                remaining--;
            }

            index = (index + 1) % n;
        }

        for (int i = 0; i < n; i++)
            if (alive[i])
                return i + 1;

        return -1;
    }

    // 4️ Using Circular Linked List
    private static int solveUsingCircularLinkedList(int n) {

        Node head = new Node(1);
        Node prev = head;

        for (int i = 2; i <= n; i++) {
            Node temp = new Node(i);
            prev.next = temp;
            prev = temp;
        }

        prev.next = head; // make circular

        Node curr = head;

        while (curr.next != curr) {

            curr.next = curr.next.next;
            curr = curr.next;
        }

        return curr.data;
    }
}