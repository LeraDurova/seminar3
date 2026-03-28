#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <algorithm>

class Task {
public:
    int value;
    int priority;
    int duration_ms;
    int steps;
    int currentStep;

    Task(int v, int p, int d, int s) : value(v), priority(p), duration_ms(d), steps(s), currentStep(0) {}

    bool isFinished() {
        return currentStep >= steps;
    }

    int getResult() {
        return value * value;
    }

    int getStepTime() {
        return duration_ms / steps;
    }
};

class VirtualThread {
private:
    std::vector<Task> tasks;

public:
    void addTask(const Task& task) {
        tasks.push_back(task);
    }

    bool hasTasks() {
        return !tasks.empty();
    }

    void runStep(int threadId) {
        if (tasks.empty()) return;

        Task* bestTask = nullptr;
        int bestIndex = -1;

        for (size_t i = 0; i < tasks.size(); i++) {
            if (!tasks[i].isFinished()) {
                if (bestTask == nullptr || tasks[i].priority > bestTask->priority) {
                    bestTask = &tasks[i];
                    bestIndex = i;
                }
            }
        }

        if (bestTask == nullptr) return;

        bestTask->currentStep++;

        int stepTime = bestTask->getStepTime();
        std::this_thread::sleep_for(std::chrono::milliseconds(stepTime));

        std::cout << "Virtual thread " << threadId << " executes step "
                  << bestTask->currentStep << "/" << bestTask->steps
                  << " of task " << bestTask->value
                  << " with priority " << bestTask->priority << std::endl;

        if (bestTask->isFinished()) {
            int result = static_cast<int>(bestTask->getResult());
            std::cout << "Virtual thread " << threadId << " completed task "
                      << bestTask->value << ": result = " << result << std::endl;
            tasks.erase(tasks.begin() + bestIndex);
        }
    }
};

class HyperThreadingSimulator {
private:
    VirtualThread thread1;
    VirtualThread thread2;

public:
    void addTaskToThread1(const Task& task) {
        thread1.addTask(task);
    }

    void addTaskToThread2(const Task& task) {
        thread2.addTask(task);
    }

    void execute() {
        while (thread1.hasTasks() || thread2.hasTasks()) {
            if (thread1.hasTasks()) {
                thread1.runStep(1);
            }
            if (thread2.hasTasks()) {
                thread2.runStep(2);
            }
        }
    }
};

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> valueDist(1, 50);
    std::uniform_int_distribution<int> priorityDist(1, 10);
    std::uniform_int_distribution<int> durationDist(200, 1000);
    std::uniform_int_distribution<int> stepsDist(2, 5);

    HyperThreadingSimulator simulator;

    int numTasks = 3;

    for (int i = 0; i < numTasks; i++) {
        int val = valueDist(gen);
        int prio = priorityDist(gen);
        int dur = durationDist(gen);
        int steps = stepsDist(gen);
        Task task(val, prio, dur, steps);
        simulator.addTaskToThread1(task);

        val = valueDist(gen);
        prio = priorityDist(gen);
        dur = durationDist(gen);
        steps = stepsDist(gen);
        Task task2(val, prio, dur, steps);
        simulator.addTaskToThread2(task2);
    }

    simulator.execute();

    return 0;
}