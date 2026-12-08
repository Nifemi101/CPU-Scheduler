#include "process.h"
#include "scheduler.h"
#include <iostream>

int main()
{

    Process processes[] = {
        {1, 10, 5},
        {2, 0, 3},
        {3, 2, 1}};

    int size = sizeof(processes) / sizeof(processes[0]);

    sortByArrival(processes, size);
    calculateSJF(processes, size);
    double avgWaitingTime = averageWaitingTime(processes, size);

    for (int i = 0; i < size; i++)
    {
        std::cout << "Process: " << processes[i].id << ", Arrival Time: " << processes[i].arrivalTime << ", Burst Time: " << processes[i].burstTime << ", Waiting Time: " << processes[i].waitingTime << ", Completion Time: " << processes[i].completionTime << '\n';
    }
    std::cout << "Average Waiting Time: " << avgWaitingTime << '\n';

    return 0;
}