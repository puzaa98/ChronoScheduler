#ifndef PROCESS_H
#define PROCESS_H

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int priority;        
    int remainingTime;
    int startTime;
    int firstStartTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    int responseTime;
};

struct GanttBlock {
    int pid;
    int start;
    int end;
};

#endif