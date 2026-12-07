#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
#include <algorithm>
#include "../../include/algorithms.h"

using namespace std;

void calculateSJF(vector<Process>& processes, vector<GanttBlock>& gantt) {
    int n = processes.size();
    int currentTime = 0, completed = 0;
    double totalWT = 0, totalTAT = 0, totalRT = 0;
    vector<bool> isCompleted(n, false); 

    cout << "\n--- [SJF DECISION EXPLAINER LOG] ---" << endl;

    while (completed != n) {
        int shortestIndex = -1;
        int minBurst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= currentTime && !isCompleted[i]) {
                if (processes[i].burstTime < minBurst) {
                    minBurst = processes[i].burstTime;
                    shortestIndex = i;
                } else if (processes[i].burstTime == minBurst) {
                    if (processes[i].arrivalTime < processes[shortestIndex].arrivalTime) {
                        shortestIndex = i;
                    }
                }
            }
        }

        if (shortestIndex == -1) {
            gantt.push_back({0, currentTime, currentTime + 1});
            currentTime++;
            continue;
        }

        int idx = shortestIndex;
        processes[idx].startTime = currentTime;
        processes[idx].firstStartTime = currentTime;

        cout << "Time " << currentTime << ": CPU selected P" << processes[idx].id 
             << " (Burst: " << processes[idx].burstTime << "). Reason: Shortest burst time." << endl;

        processes[idx].completionTime = currentTime + processes[idx].burstTime;
        processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
        processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
        processes[idx].responseTime = processes[idx].startTime - processes[idx].arrivalTime;

        gantt.push_back({processes[idx].id, currentTime, processes[idx].completionTime});
        currentTime = processes[idx].completionTime;
        isCompleted[idx] = true;
        completed++;

        totalWT += processes[idx].waitingTime;
        totalTAT += processes[idx].turnaroundTime;
        totalRT += processes[idx].responseTime;
    }

    cout << "\n--- SJF SCHEDULING RESULTS ---" << endl;
    cout << left << setw(10) << "Process" << setw(10) << "Arrival" << setw(10) << "Burst" 
         << setw(15) << "Completion" << setw(15) << "Turnaround" << setw(10) << "Waiting" 
         << setw(10) << "Response" << endl;

    for (const auto& p : processes) {
        cout << left << "P" << setw(9) << p.id << setw(10) << p.arrivalTime << setw(10) << p.burstTime 
             << setw(15) << p.completionTime << setw(15) << p.turnaroundTime << setw(10) << p.waitingTime 
             << setw(10) << p.responseTime << endl;
    }

    cout << "\nAverage Waiting Time: " << (totalWT / n) << endl;
    cout << "Average Turnaround Time: " << (totalTAT / n) << endl;
    cout << "Average Response Time: " << (totalRT / n) << endl;
}