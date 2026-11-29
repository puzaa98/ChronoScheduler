#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include "../../include/algorithms.h"

using namespace std;

void roundRobin(vector<Process>& processes, int timeQuantum, vector<GanttBlock>& gantt) {
    int n = processes.size();
    if (timeQuantum <= 0) return;

    for (int i = 0; i < n; i++) {
        processes[i].remainingTime = processes[i].burstTime;
        processes[i].completionTime = 0;
        processes[i].firstStartTime = -1;
        processes[i].startTime = 0;
        processes[i].responseTime = 0;
    }

    queue<int> readyQueue;
    int currentTime = 0;
    int completed = 0;
    int i = 0;

    // Sort by arrival time initially
    vector<int> order(n);
    for(int j=0; j<n; j++) order[j] = j;
    sort(order.begin(), order.end(), [&](int a, int b) {
        return processes[a].arrivalTime < processes[b].arrivalTime;
    });

    while (completed < n) {
        while (i < n && processes[order[i]].arrivalTime <= currentTime) {
            readyQueue.push(order[i]);
            i++;
        }

        if (readyQueue.empty()) {
            gantt.push_back({0, currentTime, currentTime + 1});
            currentTime++;
            continue;
        }

        int idx = readyQueue.front();
        readyQueue.pop();

        if (processes[idx].firstStartTime == -1) {
            processes[idx].firstStartTime = currentTime;
            processes[idx].startTime = currentTime;
            processes[idx].responseTime = currentTime - processes[idx].arrivalTime;
        }

        int execTime = min(timeQuantum, processes[idx].remainingTime);
        
        gantt.push_back({processes[idx].id, currentTime, currentTime + execTime});
        processes[idx].remainingTime -= execTime;
        currentTime += execTime;

        while (i < n && processes[order[i]].arrivalTime <= currentTime) {
            readyQueue.push(order[i]);
            i++;
        }

        if (processes[idx].remainingTime > 0) {
            readyQueue.push(idx);
        } else {
            processes[idx].completionTime = currentTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            completed++;
        }
    }

    double totalWT = 0, totalTAT = 0, totalRT = 0;
    cout << "\n--- ROUND ROBIN SCHEDULING RESULTS ---" << endl;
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