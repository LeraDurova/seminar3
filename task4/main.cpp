#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
using namespace std;
using namespace std::chrono;

class TaskTimer {
private:
    time_point<high_resolution_clock> start_time;
    time_point<high_resolution_clock> end_time;
    bool is_running;

public:
    TaskTimer() : is_running(false) {}

    void start() {
        start_time = high_resolution_clock::now();
        is_running = true;
    }

    void stop() {
        if (is_running) {
            end_time = high_resolution_clock::now();
            is_running = false;
        }
    }

    long getDuration() const {
        if (!is_running) {
            return duration_cast<milliseconds>(end_time - start_time).count();
        }
        return 0;
    }


    template<typename T>
    long measureSorting(vector<T>& data) {
        start();
        sort(data.begin(), data.end());
        stop();
        return getDuration();
    }

    template<typename Func>
    long measureFunction(Func func) {
        start();
        func();
        stop();
        return getDuration();
    }
};

int main() {
    TaskTimer timer;
    const int arr_size = 100000;
    const int num_tests = 3;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 1000000);

    cout << "measure sorting " << endl;
    cout << arr_size << " elements" << endl;

    for (int test = 1; test <= num_tests; test++) {
        vector<int> data(arr_size);
        for (int i = 0; i < arr_size; i++) {
            data[i] = dist(gen);
        }

        long duration = timer.measureSorting(data);

        cout << "test " << test << ": " << duration << " msec" << endl;

    }

    cout << "----------------------------------------" << endl;

    vector<int> data2;
    long create_time = timer.measureFunction([&]() {
        for (int i = 0; i < 100000; i++) {
            data2.push_back(i);
        }
    });
    cout << "create vect: " << create_time << " msec" << endl;

    long copy_time = timer.measureFunction([&]() {
        vector<int> data3 = data2;
    });
    cout << "copy vect: " << copy_time << " msec" << endl;

    return 0;
}