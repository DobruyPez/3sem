#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>
#include <chrono>

const int MAXN = 1000;

// Template class for 'Sub' pairs
template <typename T>
class Sub {
public:
    T value;
    int sum;

    Sub(T value, int sum) : value(value), sum(sum) {}

    bool operator<(const Sub<T>& other) const {
        return this->value < other.value;
    }

    bool operator==(const Sub<T>& other) const {
        return this->value == other.value;
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << "(" << value << ", " << sum << ")";
        return oss.str();
    }
};

// Binary search function
template <typename T>
int search(const std::vector<Sub<T>>& a, const Sub<T>& v, bool reversed) {
    if (a.empty()) return 0;

    int sign = reversed ? -1 : 1;
    int right = a.size() - 1;

    if (a[right].value * sign < v.value * sign) {
        return right + 1;
    }

    int left = 0;
    int pos = 0;

    while (right - left > 1) {
        pos = (left + right) / 2;
        if (a[pos].value == v.value) {
            return pos;
        }
        else if (a[pos].value * sign > v.value * sign) {
            right = pos;
        }
        else {
            left = pos;
        }
    }

    if (a[right].value * sign >= v.value * sign && a[left].value * sign < v.value * sign) {
        return right;
    }
    else {
        return left;
    }
}

// LIS algorithm
template <typename T>
std::pair<std::vector<int>, std::vector<std::vector<T>>> lisNumberAndLength(const std::vector<T>& input) {
    if (input.empty()) return { {0, 0}, {} };

    std::vector<std::vector<Sub<T>>> subs;
    std::vector<Sub<T>> tails;
    std::vector<std::vector<std::vector<T>>> paths; // To store the LIS paths for each length

    for (const T& e : input) {
        Sub<T> newSub(e, 0);
        int pos = search(tails, newSub, false); // row for a new sub to be placed
        int sum = 1;
        std::vector<std::vector<T>> newPaths;

        if (pos > 0) {
            const std::vector<Sub<T>>& pRow = subs[pos - 1]; // previous row
            int index = search(pRow, Sub<T>(e, 0), true);    // index of most left element <= e

            if (pRow[index].value < e) {
                index--;
            }

            sum = pRow.back().sum;
            if (index >= 0) {
                sum -= pRow[index].sum;
            }

            // Add all paths from previous row that can be extended
            const auto& prevPaths = paths[pos - 1];
            for (const auto& p : prevPaths) {
                if (p.back() < e) {
                    std::vector<T> newPath = p;
                    newPath.push_back(e);
                    newPaths.push_back(newPath);
                }
            }
        }
        else {
            // If it's the first row, start new paths
            newPaths.push_back({ e });
        }

        if (pos >= subs.size()) {
            std::vector<Sub<T>> row;
            row.emplace_back(e, sum);
            subs.push_back(row);
            tails.emplace_back(e, 0);
            paths.push_back(newPaths);
        }
        else {
            std::vector<Sub<T>>& row = subs[pos];
            Sub<T>& tail = row.back();

            if (tail.value == e) {
                tail.sum += sum;
                // Merge new paths with existing ones
                paths[pos].insert(paths[pos].end(), newPaths.begin(), newPaths.end());
            }
            else {
                row.emplace_back(e, tail.sum + sum);
                tails[pos] = Sub<T>(e, 0);
                paths[pos].insert(paths[pos].end(), newPaths.begin(), newPaths.end());
            }
        }
    }

    const std::vector<Sub<T>>& lastRow = subs.back();
    const Sub<T>& last = lastRow.back();
    return { {last.sum, (int)subs.size()}, paths.back() };
}

// Function to print all LIS
template <typename T>
void printAllLIS(const std::vector<std::vector<T>>& lis) {
    std::cout << "Found LIS sequences:" << std::endl;
    for (const auto& seq : lis) {
        for (const auto& elem : seq) {
            std::cout << elem << " ";
        }
        std::cout << std::endl;
    }
}

// Test function
void testLisNumberAndLength() {
    //std::vector<int> input = { 5, 10, 6, 12, 3, 24, 7, 8 };

    while (true) {
        int n;
        std::cout << "Enter the number of elements in the sequence: ";
        std::cin >> n;
        if (n < 0 || n >=  MAXN) {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }
        else if (std::cin.get() != (int)'\n') {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }
        else {
            std::vector<int> input(n);
            std::cout << "Enter " << n << " integers separated by spaces: ";

            for (int i = 0; i < n; ++i) {
                std::cin >> input[i];
            }
            auto start = std::chrono::high_resolution_clock::now();
            auto result = lisNumberAndLength(input);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = (std::chrono::duration_cast<std::chrono::microseconds>(end- start)).count();
            
            if (result.first[0] > 0) {
                std::cout << "This sequence has " << result.first[0]
                    << " longest increasing subsequences of length " << result.first[1] << std::endl;
                printAllLIS(result.second);
                std::cout << "duration = " << duration / result.first[0] << " microseconds" << std::endl;
                std::cout << "On = nlogn = " << n * log(n) / log(2) << std::endl;
            }
            else {
                std::cout << "UNEXPECTED ERROR" << std::endl;
            }
        }
    }
}

int main() {
    testLisNumberAndLength();
    return 0;
}
