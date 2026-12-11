#pragma once

struct Process
{
    int id;
    int arrivalTime;
    int burstTime;
    int waitingTime;
    int completionTime;
    bool completed;
    int remainingTime;
};