#include "scheduler.h"
#include <algorithm>
#include <climits>
#include <queue>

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

double averageWaitingTime(Process processes[], int size)
{
    double sumWaitingTime = 0;
    for (int i = 0; i < size; i++)
    {
        sumWaitingTime += processes[i].waitingTime;
    }
    double averageTime = sumWaitingTime / size;

    return averageTime;
}

void calculateSJF(Process processes[], int size)
{
    int clock = 0;
    int finishedCount = 0;
    while (finishedCount < size)
    {
        int shortestIndex = -1;
        int shortestBurstTime = INT_MAX;

        for (int i = 0; i < size; i++)
        {
            if (!processes[i].completed && processes[i].arrivalTime <= clock && processes[i].burstTime < shortestBurstTime)
            {
                shortestBurstTime = processes[i].burstTime;
                shortestIndex = i;
            }
        }

        if (shortestIndex != -1)
        {
            processes[shortestIndex].waitingTime = clock - processes[shortestIndex].arrivalTime;
            clock += processes[shortestIndex].burstTime;
            processes[shortestIndex].completionTime = clock;
            processes[shortestIndex].completed = true;
            finishedCount++;
        }
        else
        {
            clock++;
        }
    }
};

void calculateRoundRobin(Process processes[], int size, int quantum)
{
    std::queue<int> readyQueue;
    int clock = 0;
    int nextToArrive = 0;
    int finishedCount = 0;

    for (int i = 0; i < size; i++)
    {
        processes[i].remainingTime = processes[i].burstTime;
    }

    while (finishedCount < size)
    {
        while (nextToArrive < size && processes[nextToArrive].arrivalTime <= clock)
        {
            readyQueue.push(nextToArrive);
            nextToArrive++;
        }

        if (readyQueue.empty())
        {
            clock = processes[nextToArrive].arrivalTime;
            continue;
        }

        int current = readyQueue.front();
        readyQueue.pop();

        int slice = std::min(quantum, processes[current].remainingTime);
        clock += slice;
        processes[current].remainingTime -= slice;

        while (nextToArrive < size && processes[nextToArrive].arrivalTime <= clock)
        {
            readyQueue.push(nextToArrive);
            nextToArrive++;
        }

        if (processes[current].remainingTime > 0)
        {
            readyQueue.push(current);
        }
        else
        {
            processes[current].completionTime = clock;
            processes[current].waitingTime = clock - processes[current].arrivalTime - processes[current].burstTime;
            finishedCount++;
        }
    }
}