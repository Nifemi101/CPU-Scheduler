#include "scheduler.h"
#include <algorithm>

void sortByArrival(Process processes[], int size)
{
    Process temp;
    for (int i = 0; i < size - 1; i++)
    {
        bool swapped = false;

        for (int j = 0; j < size - i - 1; j++)
        {
            if (processes[j].arrivalTime > processes[j + 1].arrivalTime)
            {
                temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
                swapped = true;
            }
        }

        if (!swapped)
        {
            break;
        }
    }
}

void calculateFCFS(Process processes[], int size)
{
    int clock = 0;

    for (int i = 0; i < size; i++)
    {
        int startTime = std::max(clock, processes[i].arrivalTime);
        processes[i].waitingTime = startTime - processes[i].arrivalTime;
        processes[i].completionTime = startTime + processes[i].burstTime;
        clock = processes[i].completionTime;
    }
}   