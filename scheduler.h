#pragma once
#include "process.h"
void sortByArrival(Process processes[], int size);
void calculateFCFS(Process processes[], int size);
double averageWaitingTime(Process processes[], int size);
void calculateSJF(Process processes[], int size);
void calculateRoundRobin(Process processes[], int size, int quantum);