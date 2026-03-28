#include <iostream>
#include <vector>
#include <string>

class VirtualThread {
private:
    std::vector<std::string> tasks;
    int currentIndex;

public:
    VirtualThread() {
        tasks = {"Task A", "Task B", "Task C", "Task D"};
        currentIndex = 0;
    }

    bool hasMoreTasks() {
        return currentIndex < tasks.size();
    }

    void runNextTask() {
        if (hasMoreTasks()) {
            std::cout << tasks[currentIndex];
            currentIndex++;
        }
    }
};

class HyperThreadingSimulator {
private:
    VirtualThread thread1;
    VirtualThread thread2;

public:
    void execute() {
        while (thread1.hasMoreTasks() || thread2.hasMoreTasks()) {
            if (thread1.hasMoreTasks()) {
                std::cout << "Virtual thread 1 started ";
                thread1.runNextTask();
                std::cout << std::endl;
            }

            if (thread2.hasMoreTasks()) {
                std::cout << "Virtual thread 2 started ";
                thread2.runNextTask();
                std::cout << std::endl;
            }
        }
    }
};

int main() {
    HyperThreadingSimulator simulator;
    simulator.execute();
    return 0;
}