#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
#include <algorithm>
#include "../../include/algorithms.h"

using namespace std;

void runNonPreemptivePriority(vector<Process>& processes, vector<GanttBlock>& gantt) {
    int n = processes.size();
    int currentTime = 0, completed = 0;
    
    for (int i = 0; i < n; i++) {
        processes[i].completionTime = 0;
        processes[i].firstStartTime = -1;
    }

    cout << "\n--- [NON-PREEMPTIVE PRIORITY DECISION LOG] ---" << endl;

    while (completed < n) {
        int idx = -1;
        int bestPriority = -9999;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= currentTime && processes[i].completionTime == 0) {
                if (processes[i].priority > bestPriority) {
                    bestPriority = processes[i].priority;
                    idx = i;
                } else if (processes[i].priority == bestPriority) {
                    if (processes[i].arrivalTime < processes[idx].arrivalTime) idx = i;
                }
            }
        }

        if (idx == -1) {
            gantt.push_back({0, currentTime, currentTime + 1});
            currentTime++;
            continue;
        }

        processes[idx].firstStartTime = currentTime;
        processes[idx].startTime = currentTime;
        processes[idx].responseTime = currentTime - processes[idx].arrivalTime;

        cout << "Time " << currentTime << ": CPU selected P" << processes[idx].id << " (Runs to completion)." << endl;

        int execTime = processes[idx].burstTime;
        gantt.push_back({processes[idx].id, currentTime, currentTime + execTime});
        
        currentTime += execTime;
        processes[idx].completionTime = currentTime;
        processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
        processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
        completed++;
    }

    double totalWT = 0, totalTAT = 0, totalRT = 0;
    cout << "\n--- NON-PREEMPTIVE PRIORITY RESULTS ---" << endl;
    cout << left << setw(10) << "Process" << setw(10) << "Arrival" << setw(10) << "Burst" 
         << setw(15) << "Completion" << setw(15) << "Turnaround" << setw(10) << "Waiting" << setw(10) << "Response" << endl;
    for (const auto& p : processes) {
        cout << left << "P" << setw(9) << p.id << setw(10) << p.arrivalTime << setw(10) << p.burstTime 
             << setw(15) << p.completionTime << setw(15) << p.turnaroundTime << setw(10) << p.waitingTime 
             << setw(10) << p.responseTime << endl;
        totalWT += p.waitingTime; totalTAT += p.turnaroundTime; totalRT += p.responseTime;
    }
    cout << "\nAverage Waiting Time: " << (totalWT / n) << endl;
    cout << "Average Turnaround Time: " << (totalTAT / n) << endl;
    cout << "Average Response Time: " << (totalRT / n) << endl;
}