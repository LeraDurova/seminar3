#include <iostream>
#include <chrono>
#include <thread>
using namespace std;
using namespace std::chrono;
int main() {
    int N;
    cout << "Enter number of seconds: ";
    cin >> N;
    for (int i = N; i > 0; i--) {
        cout << "Left: " << i << " seconds " << endl;
        this_thread::sleep_for(milliseconds(1000));
    }
    cout << "End!" << endl;
    return 0;
}