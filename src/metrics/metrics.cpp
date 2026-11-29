#include "../../include/metrics.h"
#include <stdexcept>

using namespace std;

void calculateMetrics(vector<Process>& processes) {
    for (Process& p : processes) {
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;
        p.responseTime = p.firstStartTime - p.arrivalTime;
    }
}