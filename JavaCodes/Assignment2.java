package JavaCodes;
import java.io.*;

public class Assignment2 {

    public static void main(String[] args) {
        try {
            String n = readFirstLine("C:\\Users\\Ridham Anand\\IdeaProjects\\Projects\\src\\input1.txt").trim();

            if (!n.matches("\\d+")) {
                writeOutput("inputout.txt", "No");
                return;
            }

            String result = perfectSquareCheck(n);
            writeOutput("inputout.txt", result);

        } catch (Exception e) {
            System.out.println("Error: " + e.getMessage());
        }
    }

    // ---------- Core Logic ----------

    static String perfectSquareCheck(String n) {
        if (n.equals("0"))
            return "Yes\n0";
        if (n.equals("1"))
            return "Yes\n1";

        String low = "1";
        String high = n;

        while (compare(low, high) <= 0) {
            String mid = divideBy2(add(low, high));
            String sq = multiply(mid, mid);

            int cmp = compare(sq, n);

            if (cmp == 0) {
                return "Yes\n" + mid;
            } else if (cmp < 0) {
                low = add(mid, "1");
            } else {
                high = subtract(mid, "1");
            }
        }
        return "No";
    }

    // ---------- Big Number Utilities (ASCII digit math) ----------

    static int compare(String a, String b) {
        a = strip(a);
        b = strip(b);
        if (a.length() != b.length())
            return a.length() - b.length();
        return a.compareTo(b);
    }

    static String strip(String s) {
        return s.replaceFirst("^0+", "").isEmpty() ? "0" : s.replaceFirst("^0+", "");
    }

    static String add(String a, String b) {
        StringBuilder res = new StringBuilder();
        int i = a.length() - 1, j = b.length() - 1, carry = 0;

        while (i >= 0 || j >= 0 || carry > 0) {
            int da = (i >= 0) ? a.charAt(i--) - '0' : 0;
            int db = (j >= 0) ? b.charAt(j--) - '0' : 0;
            int sum = da + db + carry;
            res.append(sum % 10);
            carry = sum / 10;
        }
        return res.reverse().toString();
    }

    static String subtract(String a, String b) {
        // assume a >= b
        StringBuilder res = new StringBuilder();
        int i = a.length() - 1, j = b.length() - 1, borrow = 0;

        while (i >= 0) {
            int da = a.charAt(i) - '0' - borrow;
            int db = (j >= 0) ? b.charAt(j) - '0' : 0;

            if (da < db) {
                da += 10;
                borrow = 1;
            } else
                borrow = 0;

            res.append(da - db);
            i--;
            j--;
        }
        return strip(res.reverse().toString());
    }

    static String multiply(String a, String b) {
        int[] res = new int[a.length() + b.length()];

        for (int i = a.length() - 1; i >= 0; i--) {
            for (int j = b.length() - 1; j >= 0; j--) {
                int mul = (a.charAt(i) - '0') * (b.charAt(j) - '0');
                int sum = mul + res[i + j + 1];
                res[i + j + 1] = sum % 10;
                res[i + j] += sum / 10;
            }
        }

        StringBuilder sb = new StringBuilder();
        for (int x : res)
            if (!(sb.length() == 0 && x == 0))
                sb.append(x);
        return sb.length() == 0 ? "0" : sb.toString();
    }

    static String divideBy2(String s) {
        StringBuilder res = new StringBuilder();
        int carry = 0;

        for (char c : s.toCharArray()) {
            int num = carry * 10 + (c - '0');
            res.append(num / 2);
            carry = num % 2;
        }
        return strip(res.toString());
    }

    // ---------- File Utilities ---------

    static String readFirstLine(String filename) throws IOException {
        BufferedReader br = new BufferedReader(new FileReader(filename));
        String line = br.readLine();
        br.close();
        if (line == null)
            throw new IOException("Empty file");
        return line;
    }

    static void writeOutput(String filename, String data) throws IOException {
        BufferedWriter bw = new BufferedWriter(new FileWriter(filename));
        bw.write(data);
        bw.close();
    }
}
