# CPU Scheduling Simulator (C)

A terminal-based CPU scheduling simulator based on the supplied project brief.

## Features
- Enter processes with arrival time, burst time, and priority.
- FCFS scheduling.
- SJF scheduling (non-preemptive).
- Round Robin scheduling (enter a time quantum).
- Priority scheduling (non-preemptive; smaller number means higher priority).
- Gantt chart for each algorithm, including CPU idle time.
- Waiting time and turnaround time for each process.
- Average waiting/turnaround time and a comparison table.

## Compile and run

### Windows (GCC / MinGW)
```bash
gcc main.c -o cpu_scheduler.exe
cpu_scheduler.exe
```

### Linux / macOS
```bash
gcc main.c -o cpu_scheduler
./cpu_scheduler
```

## Input example
For 3 processes, enter:
- P1: arrival 0, burst 5, priority 2
- P2: arrival 1, burst 3, priority 1
- P3: arrival 2, burst 1, priority 3
- Round Robin quantum: 2

All times must be non-negative, burst time and quantum must be positive.

## Notes
- SJF and Priority are implemented as non-preemptive algorithms.
- Priority value 1 is higher priority than priority value 2.
- Process IDs are assigned automatically as P1, P2, etc.
