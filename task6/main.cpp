#include <iostream>
#include <vector>

class VirtualThread {
private:
    std::vector<int> numbers;
    size_t currentIndex;

public:
    VirtualThread(const std::vector<int>& nums) : numbers(nums), currentIndex(0) {}

    bool hasMoreTasks() {
        return currentIndex < numbers.size();
    }

    void run() {
        if (hasMoreTasks()) {
            int num = numbers[currentIndex];
            long long factorial = 1;
            for (int i = 1; i <= num; ++i) {
                factorial *= i;
            }
            std::cout << "Virtual thread " << this << " is calculating "
                      << num << "! = " << factorial << std::endl;
            currentIndex++;
        }
    }
};

class HyperThreadingSimulator {
private:
    VirtualThread thread1;
    VirtualThread thread2;
    int threadId;

public:
    HyperThreadingSimulator(const std::vector<int>& nums1, const std::vector<int>& nums2)
        : thread1(nums1), thread2(nums2), threadId(1) {}

    void execute() {
        while (thread1.hasMoreTasks() || thread2.hasMoreTasks()) {
            if (thread1.hasMoreTasks()) {
                std::cout << "Virtual thread 1 is calculating ";
                thread1.run();
            }
            if (thread2.hasMoreTasks()) {
                std::cout << "Virtual thread 2 is calculating ";
                thread2.run();
            }
        }
    }
};

int main() {
    std::vector<int> numbers = {5, 7, 10, 12};

    HyperThreadingSimulator simulator(numbers);
    simulator.execute();

    return 0;
}