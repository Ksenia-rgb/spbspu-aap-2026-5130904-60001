#include <fstream>
#include <iostream>
#include <limits>

namespace shapkin {

long long countLocalMax(long long* a, long long rows, long long cols) {
    long long count = 0;
    for (long long i = 1; i < rows - 1; i++) {
        for (long long j = 1; j < cols - 1; j++) {
            bool isMax = true;
            for (long long di = -1; di <= 1; di++) {
                for (long long dj = -1; dj <= 1; dj++) {
                    if (di == 0 && dj == 0) {
                        continue;
                    }
                    if (a[(i + di) * cols + (j + dj)] >= a[i * cols + j]) {
                        isMax = false;
                    }
                }
            }
            if (isMax) {
                count++;
            }
        }
    }
    return count;
}

void spiral(long long* a, long long rows, long long cols) {
    long long top = 0;
    long long bottom = rows - 1;
    long long left = 0;
    long long right = cols - 1;
    long long step = 1;

    while (top <= bottom && left <= right) {
        for (long long i = bottom; i >= top; i--) {
            a[i * cols + left] -= step;
            step++;
        }
        left++;

        for (long long j = left; j <= right; j++) {
            a[top * cols + j] -= step;
            step++;
        }
        top++;

        if (left <= right) {
            for (long long i = top; i <= bottom; i++) {
                a[i * cols + right] -= step;
                step++;
            }
            right--;
        }

        if (top <= bottom) {
            for (long long j = right; j >= left; j--) {

a[bottom * cols + j] -= step;
                step++;
            }
            bottom--;
        }
    }
}
 
bool readNumber(const char* s, long long& num) {
    if (s[0] == '\0') {
        return false;
    }
    num = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
        long long digit = s[i] - '0';
        if (num <= (std::numeric_limits<long long>::max() - digit) / 10) {
            num = num * 10 + digit;
        } else {
            num = std::numeric_limits<long long>::max();
        }
    }
    return true;
}

bool readArray(std::ifstream& in, long long* a, long long n) {
    for (long long i = 0; i < n; i++) {
        if (!(in >> a[i])) {
            return false;
        }
    }
    char c;
    if (in >> c) {
        return false;
    }
    return true;
}

void writeResult(std::ofstream& out, long long* a, long long rows, long long cols) {
    out << countLocalMax(a, rows, cols) << '\n';

    spiral(a, rows, cols);
    out << rows << ' ' << cols;
    for (long long i = 0; i < rows * cols; i++) {
        out << ' ' << a[i];
    }
    out << '\n';
}

}
 
int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Wrong number of arguments\n";
        return 1;
}

    long long num;
    if (!shapkin::readNumber(argv[1], num)) {
        std::cerr << "First parameter is not a number\n";
        return 1;
    }
    if (num != 1 && num != 2) {
        std::cerr << "First parameter is out of range\n";
        return 1;
    }

    std::ifstream in(argv[2]);
    if (!in) {
        std::cerr << "Cannot open input file\n";
        return 2;
    }

    long long rows, cols;
    if (!(in >> rows >> cols) || rows < 0 || cols < 0) {
        std::cerr << "Input is not a two-dimensional array\n";
        return 2;
    }
    if (rows > 0 && cols > std::numeric_limits<long long>::max() / rows) {
        std::cerr << "Matrix is too big\n";
        return 2;
    }
    long long n = rows * cols;

    std::ofstream out(argv[3]);

    if (num == 1) {
        if (n > 10000) {
            std::cerr << "Matrix is too big\n";
            return 2;
        }
        long long a[10000];
        if (!shapkin::readArray(in, a, n)) {
            std::cerr << "Input is not a two-dimensional array\n";
            return 2;
        }
        shapkin::writeResult(out, a, rows, cols);
    } else {
        long long* a = 0;
        try {
            a = new long long[n];
        } catch (...) {

std::cerr << "Not enough memory\n";
            return 2;
        }
        if (!shapkin::readArray(in, a, n)) {
            std::cerr << "Input is not a two-dimensional array\n";
            delete[] a;
            return 2;
        }
        shapkin::writeResult(out, a, rows, cols);
        delete[] a;
    }

    return 0;
}
