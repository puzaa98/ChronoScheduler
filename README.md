# ChronoScheduler

An interactive CPU scheduling simulator built as an Operating Systems course project.

**Visualize. Compare. Optimize.**

---

## About the Project

CPU scheduling decides which process gets the CPU and for how long. Different algorithms give different results in waiting time, turnaround time, response time, and fairness.

We noticed that when you study these algorithms only from slides and solve them by hand, it's hard to actually see what is happening. So we built a full-stack simulator with a modern web-based dashboard where you can enter processes, run them through different algorithms, and analyze the results side by side.

This is a learning tool first. It is not meant to replace a real OS scheduler.

---

## Key Features

- **6 Scheduling Algorithms:** FCFS, Non-Preemptive SJF, Preemptive SRTF, Round Robin (configurable quantum), Preemptive Priority, and Non-Preemptive Priority.
- **Interactive Web GUI:** Built with HTML/CSS/JS, featuring a dark-mode dashboard with separate tabs for Setup, Gantt Chart, Analytics, and Comparison.
- **Live Gantt Chart Animation:** Visualizes process execution, CPU idle periods, and preemptions block-by-block.
- **Performance Analytics:** Calculates completion time, turnaround time, waiting time, and response time, plus averages and CPU Utilization.
- **Algorithm Comparison Engine:** Runs all 6 algorithms on the same workload and highlights the best performer.
- **Recommendation Engine:** Suggests the best algorithm based on the user's goal (Lowest Waiting Time, Lowest Turnaround, Lowest Response).
- **Fairness & Aging Analysis:** Detects excessive waiting in Priority Scheduling and demonstrates how priority aging prevents starvation.
- **Decision Explainer Log:** States exactly why a process was chosen or preempted at every step.
- **CSV File Handling:** Drag-and-drop CSV upload for manual input, and export simulation reports to CSV.
- **System Metrics:** Displays live CPU Utilization and Context Switch counts.

---

## Tech Stack

- **Backend Logic:** C++
- **Frontend Interface:** HTML, CSS, JavaScript
- **Communication:** HTTP Server (using cpp-httplib)
- **Version Control:** Git + GitHub

---

## Folder Structure

```text
ChronoScheduler/
├── README.md
├── .gitignore
├── gui/
│   └── index.html
├── src/
│   ├── main.cpp
│   ├── algorithms/
│   │   ├── fcfs.cpp
│   │   ├── sjf.cpp
│   │   ├── srtf.cpp
│   │   ├── round_robin.cpp
│   │   ├── preemptive_priority.cpp
│   │   └── non_preemptive_priority.cpp
│   ├── metrics/
│   │   └── metrics.cpp
│   └── simulation/
├── include/
│   ├── algorithms.h
│   ├── process.h
│   ├── metrics.h
│   └── httplib.h
├── tests/
│   ├── Test_Cases.md
│   └── round_robin_tests.cpp
└── docs/
```

---

## How to Compile and Run

Because this project uses multiple C++ files and a web server, you must compile them all together.

**Compile:**

```bash
g++ src/main.cpp src/algorithms/fcfs.cpp src/algorithms/sjf.cpp src/algorithms/srtf.cpp src/algorithms/round_robin.cpp src/algorithms/preemptive_priority.cpp src/algorithms/non_preemptive_priority.cpp src/metrics/metrics.cpp -o chrono -lws2_32
```

**Run the Server:**

```bash
.\chrono
```

Keep the terminal open while using the GUI.

**Launch the Dashboard:**

Open `gui/index.html` in your web browser.

---

## Team

**Department of Computer Science and Engineering**  
**Metropolitan University**

| Role | Name | GitHub |
| :--- | :--- | :--- |
| Team Leader | Puza Talukder | [@puzaa98](https://github.com/puzaa98) |
| Member | Israt Zahan Moumita | [@IsratZahanMoumita](https://github.com/IsratZahanMoumita) |
| Member | Anika Tasnim | [@anika-tasnim-07](https://github.com/anika-tasnim-07) |

### Work Division

| Member | Core Work | Advanced Work |
| :--- | :--- | :--- |
| Puza (Leader) | FCFS, SJF, Gantt Chart & CPU Idle tracking, GUI development, PR Reviews & Integration | Comparison Engine, Recommendation Engine |
| Israt | SRTF, Priority Scheduling (Preemptive & Non-Preemptive) | Advanced Decision Explainer (preemption logic), fairness and aging analysis |
| Anika | Round Robin, shared metrics module (CT/TAT/WT/RT) | What-if experiment lab, test coordination |

**GitHub Evidence:** All contributions are verified via commits and Pull Requests.

- **Puza's work:** Commits on the main branch (FCFS, SJF, GUI, Comparison Engine).
- **Anika's work:** Pull Request #1 (Round Robin, Metrics, What-If Lab).
- **Israt's work:** Pull Request #3 (SRTF, Preemptive & Non-Preemptive Priority).

---

## References

1. Silberschatz, A., Galvin, P. B., & Gagne, G. *Operating System Concepts*, 10th Edition, Wiley.
2. Stallings, W. *Operating Systems: Internals and Design Principles*, Pearson.
3. Course lectures and lab materials, Operating Systems, Metropolitan University.

---

## Status

**Complete.** All algorithms, GUI features, comparison tools, and exports are fully implemented and tested.

---

**ChronoScheduler - Visualize. Compare. Optimize.**
