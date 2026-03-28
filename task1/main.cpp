#include <iostream>
#include <chrono>
#include <thread>
using namespace std;
using namespace std::chrono;
int main() {
    long sum = 0;
    int N = 1000000;
    auto start = high_resolution_clock::now();
    for (int i = 1; i <= N; i++) {
        sum += i;
    }
    auto end = high_resolution_clock::now();
    auto dur = duration_cast<chrono::milliseconds>(end - start);
    cout << "duration: " << dur.count() << " msec" << endl;
    return 0;
}