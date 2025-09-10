#include <cmath> // Enables llround in C++
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>

// Helper: converts string s of number in base `base` to int64_t
long long baseToDecimal(const std::string& s, int base) {
    long long res = 0;
    for (char ch : s) {
        int digit;
        if ('0' <= ch && ch <= '9') digit = ch - '0';
        else if ('a' <= ch && ch <= 'z') digit = ch - 'a' + 10;
        else if ('A' <= ch && ch <= 'Z') digit = ch - 'A' + 10;
        else continue;
        res = res * base + digit;
    }
    return res;
}

// Parse JSON in a naive way (adapt as needed for multiline, large input)
void parseJSON(const std::string& filename,
               std::vector<int>& xs,
               std::vector<long long>& ys) {
    std::ifstream in(filename);
    if (!in) { std::cerr << "Cannot open " << filename << std::endl; exit(1); }
    std::string line;
    bool keys_section = true;
    int n = 0, k = 0;
    while (std::getline(in, line)) {
        line.erase(remove(line.begin(), line.end(), ' '), line.end());
        if (line.find("\"n\":") != std::string::npos) {
            n = std::stoi(std::string(line.substr(line.find(":")+1)));
        }
        else if (line.find("\"k\":") != std::string::npos) {
            k = std::stoi(std::string(line.substr(line.find(":")+1)));
        }
        else if (line.find("\"base\":") != std::string::npos) {
            int base = std::stoi(line.substr(line.find(":")+2, line.find(",")-line.find(":")+1));
            std::getline(in, line);
            // Get index:
            size_t begin = line.find("\"value\":");
            std::string val = line.substr(begin + 9);
            val.erase(std::remove(val.begin(), val.end(), ','), val.end());
            val.erase(std::remove(val.begin(), val.end(), '\"'), val.end());
            // Find the key index above (eg. "1":)
            std::string previous = line;
            int idx = xs.size() + 1;
            xs.push_back(idx);
            ys.push_back(baseToDecimal(val, base));
        }
    }
}

// Lagrange interpolation at x = 0
long long lagrange_at_zero(const std::vector<int>& xs, const std::vector<long long>& ys) {
    int n = xs.size();
    long double C = 0;
    for (int i = 0; i < n; ++i) {
        long double term = ys[i];
        for (int j = 0; j < n; ++j) {
            if (j != i) {
                term *= (0.0 - xs[j]) / (xs[i] - xs[j]);
            }
        }
        C += term;
    }
    return llround(C); // round to nearest integer
}

int main() {
    std::vector<int> xs;
    std::vector<long long> ys;
    parseJSON("input.json", xs, ys);

    // Use only first k points (if needed),
    // otherwise use all (as per assignment instructions)
    // Here uses all for maximum validation.
    std::cout << "Number of points: " << xs.size() << std::endl;
    std::cout << "x_i\t y_i" << std::endl;
    for (size_t i = 0; i < xs.size(); ++i) {
        std::cout << xs[i] << "\t" << ys[i] << std::endl;
    }
    long long constant = lagrange_at_zero(xs, ys);
    std::cout << "Polynomial's constant term (secret): " << constant << std::endl;
    return 0;
}