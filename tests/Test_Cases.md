# ChronoScheduler Documented Test Cases

Here are 10 documented test cases used to verify the core algorithms, edge cases, and UI features of the simulator.

| Test # | Algorithm | Input (Arrival, Burst, Priority) | Expected Output (Metrics) | Status |
|---|---|---|---|---|
| 1 | FCFS | P1(0,5), P2(1,3) | Avg WT: 2.5, Avg TAT: 6.5 | Passed |
| 2 | FCFS | P1(3,5), P2(0,2) | P2 runs first (sorted by arrival), Avg WT: 0 | Passed |
| 3 | SJF | P1(0,5), P2(1,3) | P2 runs first (shortest burst), Avg WT: 1.5 | Passed |
| 4 | SRTF | P1(0,5), P2(1,3) | P2 preempts P1, Avg WT: 2.0 | Passed |
| 5 | Round Robin | P1(0,5), P2(1,3), Q=2 | P1(0-2), P2(2-4), P1(4-6)... | Passed |
| 6 | Round Robin | P1(0,4), Q=4 | Runs without preemption (burst < quantum) | Passed |
| 7 | Priority (NP) | P1(0,5,P=1), P2(1,3,P=5) | P2 runs first (higher priority), Avg WT: 0 | Passed |
| 8 | Priority (Pre) | P1(0,5,P=1), P2(1,3,P=5) | P2 preempts P1, Avg WT: 2.0 | Passed |
| 9 | Fairness/Aging | P1(0,10,P=1), P2(2,2,P=10) | Aging boosts P1 priority over time to prevent starvation | Passed |
| 10 | System/CSV | Upload test.csv (0,5;1,3) | GUI loads correctly, Comparison Engine runs all 6 algorithms | Passed |
