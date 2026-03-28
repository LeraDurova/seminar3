#include <iostream>
#include <chrono>
#include <thread>
using namespace std;
using namespace std::chrono;
int main() {
    int N;
    cout << "Enter number of seconds: ";
    cin >> N;
    seconds sec(N);
    hours h = duration_cast<hours>(sec);
    seconds left1 = sec - h;
    minutes m = duration_cast<minutes>(left1);
    seconds left2 = left1 - m;
    seconds s = duration_cast<seconds>(left2);
    cout << h.count() << " h " << m.count() << " min " << s.count() << " sec "<< endl;
    return 0;
}