#include "process.h"
#include "scheduler.h"
#include <iostream>

int main()
{

    Process processes[] = {
        {1, 4, 5},
        {2, 0, 3},
        {3, 2, 1}
    };

    int size = sizeof(processes) / sizeof(processes[0]);

    sortByArrival(processes, size);

    for(int i = 0; i < size; i++){
        std::cout<< "Process: " << processes[i].id << ", Arrival Time: " << processes[i].arrivalTime << ", Burst Time: " << processes[i].burstTime << '\n';
    };

    return 0;
}