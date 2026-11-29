#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include "../include/httplib.h"
#include "../include/algorithms.h"

using namespace std;

// Helper to parse processes from string
vector<Process> parseProcesses(string dataStr) {
    vector<Process> processes;
    stringstream ss(dataStr);
    string processStr;
    int id = 1;

    while (getline(ss, processStr, ';')) {
        stringstream pss(processStr);
        string a, b, p;
        getline(pss, a, ',');
        getline(pss, b, ',');
        getline(pss, p, ',');
        
        Process proc;
        proc.id = id++;
        proc.arrivalTime = stoi(a);
        proc.burstTime = stoi(b);
        proc.priority = p.empty() ? 1 : stoi(p);
        proc.remainingTime = proc.burstTime;
        proc.startTime = 0; 
        proc.firstStartTime = -1; 
        proc.completionTime = 0;
        proc.responseTime = 0;
        proc.turnaroundTime = 0;
        proc.waitingTime = 0;
        processes.push_back(proc);
    }
    return processes;
}

// Helper to calculate CPU Util & Throughput
string getSystemMetrics(vector<GanttBlock>& gantt) {
    if (gantt.empty()) return "CPU Utilization: 0%\nThroughput: 0.00\nContext Switches: 0\n";
    int endTime = gantt.back().end;
    int busyTime = 0;
    int contextSwitches = 0;
    
    for (size_t i = 0; i < gantt.size(); i++) {
        if (gantt[i].pid != 0) busyTime += (gantt[i].end - gantt[i].start);
        if (i > 0 && gantt[i].pid != gantt[i-1].pid) contextSwitches++;
    }
    
    double util = ((double)busyTime / endTime) * 100;
    double throughput = (double)gantt.size() / endTime; 

    stringstream ss;
    ss << "CPU Utilization: " << fixed << setprecision(2) << util << "%\n";
    ss << "Throughput: " << fixed << setprecision(2) << throughput << " processes/unit\n";
    ss << "Context Switches: " << contextSwitches << "\n";
    return ss.str();
}

int main() {
    httplib::Server svr;

    // Endpoint for Single Algorithm Run
    svr.Post("/run", [](const httplib::Request& req, httplib::Response& res) {
        string body = req.body;
        size_t p1 = body.find('|');
        string algo = body.substr(0, p1);
        size_t p2 = body.find('|', p1 + 1);
        int quantum = stoi(body.substr(p1 + 1, p2 - p1 - 1));
        
        vector<Process> processes = parseProcesses(body.substr(p2 + 1));
        vector<GanttBlock> gantt;

        stringstream buffer;
        streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

        if (algo == "fcfs") calculateFCFS(processes, gantt);
        else if (algo == "sjf") calculateSJF(processes, gantt);
        else if (algo == "round_robin") roundRobin(processes, quantum, gantt);
        else if (algo == "srtf") calculateSRTF(processes, gantt);
        else if (algo == "priority_preemptive") runPreemptivePriority(processes, gantt);
        else if (algo == "priority_non_preemptive") runNonPreemptivePriority(processes, gantt);

        cout.rdbuf(oldCout); 
        string outputText = buffer.str();
        
        outputText += "\n--- SYSTEM METRICS ---\n" + getSystemMetrics(gantt) + "\n";

        string ganttData = "";
        for (const auto& block : gantt) {
            ganttData += "P" + to_string(block.pid) + "," + to_string(block.start) + "," + to_string(block.end) + "|";
        }

        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_content(outputText + "@@@" + ganttData, "text/plain");
    });

    // Endpoint for Comparison & Recommendation
    svr.Post("/compare", [](const httplib::Request& req, httplib::Response& res) {
        string body = req.body;
        
        // Read the dynamic quantum from the request
        size_t delimiterPos = body.find('|');
        int compareQuantum = stoi(body.substr(0, delimiterPos));
        string dataStr = body.substr(delimiterPos + 1);

        string algos[] = {"fcfs", "sjf", "srtf", "round_robin", "priority_preemptive", "priority_non_preemptive"};
        string names[] = {"FCFS", "SJF", "SRTF", "Round Robin (Q=" + to_string(compareQuantum) + ")", "Priority (Preemptive)", "Priority (Non-Preemptive)"};
        
        stringstream result;
        result << left << setw(25) << "Algorithm" << setw(15) << "Avg WT" << setw(15) << "Avg TAT" << setw(15) << "Avg RT" << endl;
        result << string(70, '-') << endl;

        double bestWT = 999999, bestTAT = 999999, bestRT = 999999;
        vector<string> bestWTNames, bestTATNames, bestRTNames;

        for (int i = 0; i < 6; i++) {
            vector<Process> procs = parseProcesses(dataStr);
            vector<GanttBlock> gantt;
            
            stringstream buffer;
            streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

            if (algos[i] == "fcfs") calculateFCFS(procs, gantt);
            else if (algos[i] == "sjf") calculateSJF(procs, gantt);
            else if (algos[i] == "srtf") calculateSRTF(procs, gantt);
            else if (algos[i] == "round_robin") roundRobin(procs, compareQuantum, gantt);
            else if (algos[i] == "priority_preemptive") runPreemptivePriority(procs, gantt);
            else if (algos[i] == "priority_non_preemptive") runNonPreemptivePriority(procs, gantt);

            cout.rdbuf(oldCout);

            double wt = 0, tat = 0, rt = 0;
            for (const auto& p : procs) {
                wt += p.waitingTime;
                tat += p.turnaroundTime;
                rt += p.responseTime;
            }
            int n = procs.size();
            if (n > 0) { wt /= n; tat /= n; rt /= n; }

            result << left << setw(25) << names[i] << setw(15) << fixed << setprecision(2) << wt << setw(15) << tat << setw(15) << rt << endl;

            // Check for ties
            if (wt < bestWT - 0.01) { bestWT = wt; bestWTNames.clear(); bestWTNames.push_back(names[i]); }
            else if (abs(wt - bestWT) <= 0.01) bestWTNames.push_back(names[i]);

            if (tat < bestTAT - 0.01) { bestTAT = tat; bestTATNames.clear(); bestTATNames.push_back(names[i]); }
            else if (abs(tat - bestTAT) <= 0.01) bestTATNames.push_back(names[i]);

            if (rt < bestRT - 0.01) { bestRT = rt; bestRTNames.clear(); bestRTNames.push_back(names[i]); }
            else if (abs(rt - bestRT) <= 0.01) bestRTNames.push_back(names[i]);
        }

        auto printWinners = [](string goal, vector<string>& names, double score) {
            string res = "Goal: " + goal + " -> ";
            if (names.empty()) return res + "None\n";
            for (size_t i = 0; i < names.size(); i++) {
                res += names[i];
                if (i < names.size() - 1) res += " & ";
            }
            // Truncate float to 2 decimal places for clean display
            stringstream scoreStr;
            scoreStr << fixed << setprecision(2) << score;
            res += " (Score: " + scoreStr.str() + ")\n";
            return res;
        };

        result << "\n=== RECOMMENDATION ENGINE ===\n";
        result << printWinners("Lowest Waiting Time", bestWTNames, bestWT);
        result << printWinners("Lowest Turnaround", bestTATNames, bestTAT);
        result << printWinners("Lowest Response", bestRTNames, bestRT);

        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_content(result.str(), "text/plain");
    });

    cout << "=================================================" << endl;
    cout << "ChronoScheduler Server is running on http://localhost:8080" << endl;
    cout << "=================================================" << endl;
    
    svr.listen("localhost", 8080);

    return 0;
}