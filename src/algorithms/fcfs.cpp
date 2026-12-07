#include <iostream>
#include <iomanip>
#include <algorithm> 
#include "../../include/algorithms.h"

using namespace std;

void calculateFCFS(vector<Process>& processes, vector<GanttBlock>& gantt) {
    sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    double totalWT = 0, totalTAT = 0, totalRT = 0;

    cout << "\n--- [FCFS DECISION EXPLAINER LOG] ---" << endl;

    for (size_t i = 0; i < processes.size(); i++) {
        if (currentTime < processes[i].arrivalTime) {
            cout << "CPU Idle from time " << currentTime << " to " << processes[i].arrivalTime << endl;
            gantt.push_back({0, currentTime, processes[i].arrivalTime}); // 0 means Idle
            currentTime = processes[i].arrivalTime;
        }

        processes[i].startTime = currentTime;
        processes[i].firstStartTime = currentTime;

        cout << "Time " << currentTime << ": CPU selected P" << processes[i].id << " (First in queue)." << endl;

        processes[i].completionTime = currentTime + processes[i].burstTime;
        processes[i].turnaroundTime = processes[i].completionTime - processes[i].arrivalTime;
        processes[i].waitingTime = processes[i].turnaroundTime - processes[i].burstTime;
        processes[i].responseTime = processes[i].startTime - processes[i].arrivalTime;

        gantt.push_back({processes[i].id, currentTime, processes[i].completionTime});
        currentTime = processes[i].completionTime;

        totalWT += processes[i].waitingTime;
        totalTAT += processes[i].turnaroundTime;
        totalRT += processes[i].responseTime;
    }

    cout << "\n--- FCFS SCHEDULING RESULTS ---" << endl;
    cout << left << setw(10) << "Process" << setw(10) << "Arrival" << setw(10) << "Burst" 
         << setw(15) << "Completion" << setw(15) << "Turnaround" << setw(10) << "Waiting" 
         << setw(10) << "Response" << endl;

    for (const auto& p : processes) {
        cout << left << "P" << setw(9) << p.id << setw(10) << p.arrivalTime << setw(10) << p.burstTime 
             << setw(15) << p.completionTime << setw(15) << p.turnaroundTime << setw(10) << p.waitingTime 
             << setw(10) << p.responseTime << endl;
    }

    cout << "\nAverage Waiting Time: " << (totalWT / processes.size()) << endl;
    cout << "Average Turnaround Time: " << (totalTAT / processes.size()) << endl;
    cout << "Average Response Time: " << (totalRT / processes.size()) << endl;
}