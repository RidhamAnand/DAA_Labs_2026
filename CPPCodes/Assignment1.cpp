#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <cmath>
#include <iomanip>

std::mt19937 rng(std::random_device{}());

// Function declarations
void generateAndCalculateMax(int n);
void generateAndCalculateDerangement(int n);
void shuffleArray(std::vector<int> &arr);
int countMax(const std::vector<int> &arr);
int countIfSpecial(const std::vector<int> &arr);

int main() {
    for (int n = 20; n < 1'000'000; n *= 2) {
        generateAndCalculateMax(n);
        generateAndCalculateDerangement(n);
        std::cout << "------------------------------------\n";
    }
    return 0;
}

void generateAndCalculateMax(int n) {
    long long totalCounts = 0;
    int numberOfPermutations = 100000;

    for (int k = 0; k < numberOfPermutations; k++) {
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = i + 1;

        shuffleArray(arr);
        totalCounts += countMax(arr);
    }

    double avg = static_cast<double>(totalCounts) / numberOfPermutations;
    double lnN = std::log(n);

    std::cout << "Size = " << n 
              << " | Avg = " << std::fixed << std::setprecision(6) << avg 
              << " | ln(n) = " << lnN << "\n";
}

void generateAndCalculateDerangement(int n) {
    long long totalCount = 0;
    int numberOfPermutations = 100000;

    for (int k = 0; k < numberOfPermutations; k++) {
        std::vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = i + 1;

        shuffleArray(arr);
        totalCount += countIfSpecial(arr);
    }

    double prob = static_cast<double>(totalCount) / numberOfPermutations;
    double val = 1.0 / std::exp(1.0);

    std::cout << "Size = " << n 
              << " | Prob = " << std::fixed << std::setprecision(6) << prob 
              << " | 1/e = " << val << "\n";
}

void shuffleArray(std::vector<int> &arr) {
    for (int i = arr.size() - 1; i > 0; i--) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        std::swap(arr[i], arr[j]);
    }
}

int countMax(const std::vector<int> &arr) {
    int maxVal = INT_MIN;
    int counts = 0;

    for (int value : arr) {
        if (value > maxVal) {
            counts++;
            maxVal = value;
        }
    }

    return counts;
}

int countIfSpecial(const std::vector<int> &arr) {
    for (size_t i = 0; i < arr.size(); i++) {
        if (arr[i] == i + 1) return 0;
    }
    return 1;
}