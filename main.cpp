#include "process.h"
#include "scheduler.h"
#include <iostream>

int main()
{

    Process processes[] = {
        {1, 0, 7},
        {2, 2, 4},
        {3, 4, 1},
        {4, 5, 4}};

    int size = sizeof(processes) / sizeof(processes[0]);
    calculateFCFS(processes, size);
    double fcfsAverage = averageWaitingTime(processes, size);
    calculateSJF(processes, size);
    double sjfAverage = averageWaitingTime(processes, size);
    calculateRoundRobin(processes, size, 2);
    double rrAverage = averageWaitingTime(processes, size);

    std::cout << "FCFS Average Waiting Time: " << fcfsAverage << '\n';
    std::cout << "SJF Average Waiting Time: " << sjfAverage << '\n';
    std::cout << "Round Robin Average Waiting Time: " << rrAverage << '\n';

    return 0;
}