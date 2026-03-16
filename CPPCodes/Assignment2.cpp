#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

// ---------- Big Number Utilities ----------
std::string strip(const std::string &s) {
    size_t pos = s.find_first_not_of('0');
    return (pos == std::string::npos) ? "0" : s.substr(pos);
}

int compare(const std::string &a, const std::string &b) {
    std::string aa = strip(a);
    std::string bb = strip(b);
    if (aa.size() != bb.size()) return (int)aa.size() - (int)bb.size();
    return aa.compare(bb);
}

std::string add(const std::string &a, const std::string &b) {
    std::string res;
    int i = (int)a.size() - 1;
    int j = (int)b.size() - 1;
    int carry = 0;

    while (i >= 0 || j >= 0 || carry) {
        int da = (i >= 0) ? a[i--] - '0' : 0;
        int db = (j >= 0) ? b[j--] - '0' : 0;
        int sum = da + db + carry;
        res.push_back(sum % 10 + '0');
        carry = sum / 10;
    }

    std::reverse(res.begin(), res.end());
    return res;
}

std::string subtract(const std::string &a, const std::string &b) {
    // assume a >= b
    std::string res;
    int i = (int)a.size() - 1;
    int j = (int)b.size() - 1;
    int borrow = 0;

    while (i >= 0) {
        int da = a[i] - '0' - borrow;
        int db = (j >= 0) ? b[j] - '0' : 0;

        if (da < db) {
            da += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        res.push_back(da - db + '0');
        i--;
        j--;
    }

    std::reverse(res.begin(), res.end());
    return strip(res);
}

std::string multiply(const std::string &a, const std::string &b) {
    int n = (int)a.size();
    int m = (int)b.size();
    std::vector<int> res(n + m, 0);

    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            int mul = (a[i] - '0') * (b[j] - '0');
            int sum = mul + res[i + j + 1];
            res[i + j + 1] = sum % 10;
            res[i + j] += sum / 10;
        }
    }

    std::string s;
    for (int x : res)
        if (!(s.empty() && x == 0))
            s.push_back(x + '0');

    return s.empty() ? "0" : s;
}

std::string divideBy2(const std::string &s) {
    std::string res;
    int carry = 0;

    for (char c : s) {
        int num = carry * 10 + (c - '0');
        res.push_back(num / 2 + '0');
        carry = num % 2;
    }

    return strip(res);
}

// ---------- Core Logic ----------
std::string perfectSquareCheck(const std::string &n) {
    if (n == "0") return "Yes\n0";
    if (n == "1") return "Yes\n1";

    std::string low = "1";
    std::string high = n;

    while (compare(low, high) <= 0) {
        std::string mid = divideBy2(add(low, high));
        std::string sq = multiply(mid, mid);
        int cmp = compare(sq, n);

        if (cmp == 0) return "Yes\n" + mid;
        else if (cmp < 0) low = add(mid, "1");
        else high = subtract(mid, "1");
    }

    return "No";
}

// ---------- File Utilities ----------
std::string readFirstLine(const std::string &filename) {
    std::ifstream fin(filename);
    if (!fin) throw std::runtime_error("Cannot open file");
    std::string line;
    std::getline(fin, line);
    fin.close();
    if (line.empty()) throw std::runtime_error("Empty file");
    return line;
}

void writeOutput(const std::string &filename, const std::string &data) {
    std::ofstream fout(filename);
    fout << data;
    fout.close();
}

// ---------- Main ----------
int main() {
    try {
        std::string n = readFirstLine("C:\\Users\\Ridham Anand\\IdeaProjects\\Projects\\src\\input1.txt");
        n = strip(n);

        for (char c : n)
            if (!isdigit(c)) {
                writeOutput("inputout.txt", "No");
                return 0;
            }

        std::string result = perfectSquareCheck(n);
        writeOutput("inputout.txt", result);

    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}   