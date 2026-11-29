#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
#include <algorithm>
#include <string>

using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int priority;       
    int effectivePriority;
    int startTime = -1;
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
    int responseTime = -1;
    int agingBoosts = 0;
    bool completed = false;
    bool started = false;
};

struct GanttBlock {
    int pid; // -1 for IDLE
    int start;
    int end;
};

void printGanttChart(const vector<GanttBlock>& gantt) {
    cout << "\n--- [GANTT CHART] ---\n";
    for (const auto& block : gantt) {
        if (block.pid == -1) {
            cout << "| IDLE (" << block.start << "-" << block.end << ") ";
        } else {
            cout << "| P" << block.pid << " (" << block.start << "-" << block.end << ") ";
        }
    }
    cout << "|\n";
}

void printMetricsTable(const vector<Process>& procs) {
    double totalWT = 0.0, totalTAT = 0.0, totalRT = 0.0;
    int n = static_cast<int>(procs.size());

    cout << "\n--- [PROCESS METRICS] ---\n";
    cout << left
         << setw(6)  << "PID"
         << setw(8)  << "Arr"
         << setw(8)  << "Burst"
         << setw(8)  << "Prio"
         << setw(8)  << "EffP"
         << setw(8)  << "Start"
         << setw(8)  << "Comp"
         << setw(8)  << "TAT"
         << setw(8)  << "WT"
         << setw(8)  << "RT"
         << setw(8)  << "Boosts" << "\n";

    for (const auto& p : procs) {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        totalRT += p.responseTime;

        cout << left
             << setw(6)  << ("P" + to_string(p.id))
             << setw(8)  << p.arrivalTime
             << setw(8)  << p.burstTime
             << setw(8)  << p.priority
             << setw(8)  << p.effectivePriority
             << setw(8)  << p.startTime
             << setw(8)  << p.completionTime
             << setw(8)  << p.turnaroundTime
             << setw(8)  << p.waitingTime
             << setw(8)  << p.responseTime
             << setw(8)  << p.agingBoosts << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time (WT):    " << (n > 0 ? totalWT / n : 0.0) << "\n";
    cout << "Average Turnaround Time (TAT): " << (n > 0 ? totalTAT / n : 0.0) << "\n";
    cout << "Average Response Time (RT):    " << (n > 0 ? totalRT / n : 0.0) << "\n";
}

void printFairnessAndAgingReport(const vector<Process>& procs, int agingThreshold, int agingIncrement) {
    int n = static_cast<int>(procs.size());
    int minWT = INT_MAX, maxWT = 0, totalBoosts = 0;
    double sumWT = 0.0;

    for (const auto& p : procs) {
        minWT = min(minWT, p.waitingTime);
        maxWT = max(maxWT, p.waitingTime);
        sumWT += p.waitingTime;
        totalBoosts += p.agingBoosts;
    }

    double avgWT = (n > 0) ? (sumWT / n) : 0.0;
    double variance = 0.0;
    for (const auto& p : procs) {
        double diff = p.waitingTime - avgWT;
        variance += diff * diff;
    }
    double stdDevWT = (n > 0) ? variance / n : 0.0;

    cout << "\n--- [FAIRNESS & AGING ANALYSIS] ---\n";
    cout << "Priority Convention: Higher number = Higher priority\n";
    cout << "Aging Policy:        +" << agingIncrement
         << " priority boost every " << agingThreshold << " waiting ticks (non-preemptive)\n";
    cout << "Min Waiting Time:    " << (n > 0 ? minWT : 0) << "\n";
    cout << "Max Waiting Time:    " << maxWT << "\n";
    cout << "WT Spread (Max-Min): " << (n > 0 ? (maxWT - minWT) : 0) << "\n";
    cout << fixed << setprecision(2);
    cout << "WT Variance:         " << stdDevWT << "\n";
    cout << "Total Aging Boosts:  " << totalBoosts << "\n";

    for (const auto& p : procs) {
        cout << "  - P" << p.id
             << ": Base Prio=" << p.priority
             << ", Final Effective Prio=" << p.effectivePriority
             << ", Boosts=" << p.agingBoosts
             << ", WT=" << p.waitingTime << "\n";
    }
}

void runNonPreemptivePriority(vector<Process> procs, int agingThreshold = 3, int agingIncrement = 1) {
    int n = static_cast<int>(procs.size());
    int completedCount = 0;
    int currentTime = 0;

    for (auto& p : procs) {
        p.effectivePriority = p.priority;
    }

    vector<string> decisionLog;
    vector<GanttBlock> gantt;

    // Jump to earliest arrival if first process arrives after t = 0
    int earliestArrival = INT_MAX;
    for (const auto& p : procs) {
        earliestArrival = min(earliestArrival, p.arrivalTime);
    }
    if (n > 0 && earliestArrival > 0) {
        gantt.push_back({-1, 0, earliestArrival});
        decisionLog.push_back("[t=0.." + to_string(earliestArrival) +
                             "] CPU IDLE. Reason: No process has arrived yet.");
        currentTime = earliestArrival;
    }

    while (completedCount < n) {
        // Collect indices of arrived, uncompleted processes
        vector<int> readyIndices;
        for (int i = 0; i < n; ++i) {
            if (!procs[i].completed && procs[i].arrivalTime <= currentTime) {
                readyIndices.push_back(i);
            }
        }

        // If ready queue is empty, advance to next arrival
        if (readyIndices.empty()) {
            int nextArrival = INT_MAX;
            for (const auto& p : procs) {
                if (!p.completed) {
                    nextArrival = min(nextArrival, p.arrivalTime);
                }
            }
            if (nextArrival != INT_MAX && nextArrival > currentTime) {
                gantt.push_back({-1, currentTime, nextArrival});
                decisionLog.push_back("[t=" + to_string(currentTime) + ".." + to_string(nextArrival) +
                                     "] CPU IDLE. Reason: Ready queue empty until next arrival.");
                currentTime = nextArrival;
            }
            continue;
        }

        // Select highest effective priority (higher number = higher priority)
        // Tie-breakers: 1) earlier arrivalTime, 2) smaller process ID
        int chosenIdx = readyIndices[0];
        for (int idx : readyIndices) {
            if (procs[idx].effectivePriority != procs[chosenIdx].effectivePriority) {
                if (procs[idx].effectivePriority > procs[chosenIdx].effectivePriority) {
                    chosenIdx = idx;
                }
            } else if (procs[idx].arrivalTime != procs[chosenIdx].arrivalTime) {
                if (procs[idx].arrivalTime < procs[chosenIdx].arrivalTime) {
                    chosenIdx = idx;
                }
            } else if (procs[idx].id < procs[chosenIdx].id) {
                chosenIdx = idx;
            }
        }

        Process& cur = procs[chosenIdx];
        int startT = currentTime;
        int endT = currentTime + cur.burstTime;

        cur.startTime = startT;
        cur.responseTime = startT - cur.arrivalTime;
        cur.completionTime = endT;
        cur.turnaroundTime = cur.completionTime - cur.arrivalTime;
        cur.waitingTime = cur.startTime - cur.arrivalTime;
        cur.completed = true;
        cur.started = true;
        completedCount++;

        gantt.push_back({cur.id, startT, endT});

        string reason = "Highest priority in ready queue (Effective Prio=" +
                        to_string(cur.effectivePriority) + ", Base Prio=" + to_string(cur.priority) +
                        ", WT=" + to_string(cur.waitingTime) + "; non-preemptive until completion).";
        decisionLog.push_back("[t=" + to_string(startT) + ".." + to_string(endT) +
                             "] CPU selected P" + to_string(cur.id) + ". Reason: " + reason);

        // Advance clock to completion of this non-preemptive burst
        currentTime = endT;

        // Apply aging to remaining uncompleted processes that have arrived by currentTime
        if (agingThreshold > 0 && agingIncrement > 0) {
            for (int i = 0; i < n; ++i) {
                if (!procs[i].completed && procs[i].arrivalTime <= currentTime) {
                    int waitedSoFar = currentTime - procs[i].arrivalTime;
                    int expectedBoosts = waitedSoFar / agingThreshold;
                    if (expectedBoosts > procs[i].agingBoosts) {
                        int newBoosts = expectedBoosts - procs[i].agingBoosts;
                        int addedPrio = newBoosts * agingIncrement;
                        procs[i].agingBoosts = expectedBoosts;
                        procs[i].effectivePriority += addedPrio;

                        decisionLog.push_back("[t=" + to_string(currentTime) +
                                             "] Aging boost for P" + to_string(procs[i].id) +
                                             ": waited=" + to_string(waitedSoFar) +
                                             " ticks -> +" + to_string(addedPrio) +
                                             " priority (New Effective Prio=" +
                                             to_string(procs[i].effectivePriority) + ").");
                    }
                }
            }
        }
    }

    cout << "\n--- [PRIORITY SCHEDULING (NON-PREEMPTIVE) DECISION EXPLAINER LOG] ---\n";
    for (const auto& entry : decisionLog) {
        cout << entry << "\n";
    }

    printGanttChart(gantt);
    printMetricsTable(procs);
    printFairnessAndAgingReport(procs, agingThreshold, agingIncrement);
}

int main() {
    int n;
    cout << "Enter the number of processes: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number of processes.\n";
        return 1;
    }

    vector<Process> procs(n);
    for (int i = 0; i < n; ++i) {
        procs[i].id = i + 1;
        cout << "Enter Arrival Time for P" << procs[i].id << ": ";
        cin >> procs[i].arrivalTime;
        cout << "Enter Burst Time for P" << procs[i].id << ": ";
        cin >> procs[i].burstTime;
        cout << "Enter Priority for P" << procs[i].id << " (higher number = higher priority): ";
        cin >> procs[i].priority;
    }

    int agingThreshold = 3;
    int agingIncrement = 1;
    cout << "Enter Aging Threshold (ticks waiting before boost, e.g. 3): ";
    cin >> agingThreshold;
    cout << "Enter Aging Boost Increment (e.g. 1): ";
    cin >> agingIncrement;

    runNonPreemptivePriority(procs, agingThreshold, agingIncrement);
    return 0;
}
