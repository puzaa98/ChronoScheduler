#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include "process.h"

void calculateFCFS(std::vector<Process>& processes, std::vector<GanttBlock>& gantt);
void calculateSJF(std::vector<Process>& processes, std::vector<GanttBlock>& gantt);
void calculateSRTF(std::vector<Process>& processes, std::vector<GanttBlock>& gantt);
void roundRobin(std::vector<Process>& processes, int timeQuantum, std::vector<GanttBlock>& gantt);
void runPreemptivePriority(std::vector<Process>& processes, std::vector<GanttBlock>& gantt);
void runNonPreemptivePriority(std::vector<Process>& processes, std::vector<GanttBlock>& gantt);

#endif