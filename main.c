#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50
#define MAX_SEGMENTS 10000

typedef struct {
    int pid, arrival, burst, priority;
    int waiting, turnaround, completion;
    int remaining;
} Process;

typedef struct {
    int pid;       /* 0 means CPU idle */
    int start, end;
} Segment;

typedef struct {
    char name[20];
    double avg_wait, avg_turnaround;
} Result;

void addSegment(Segment gantt[], int *count, int pid, int start, int end) {
    if (end <= start) return;
    if (*count > 0 && gantt[*count - 1].pid == pid &&
        gantt[*count - 1].end == start) {
        gantt[*count - 1].end = end;
        return;
    }
    if (*count < MAX_SEGMENTS) {
        gantt[*count].pid = pid;
        gantt[*count].start = start;
        gantt[*count].end = end;
        (*count)++;
    }
}

void copyProcesses(Process dest[], Process src[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
        dest[i].waiting = dest[i].turnaround = dest[i].completion = 0;
        dest[i].remaining = dest[i].burst;
    }
}

void printGantt(Segment gantt[], int count) {
    printf("\nGantt Chart:\n");
    for (int i = 0; i < count; i++) {
        if (gantt[i].pid == 0) printf("| IDLE ");
        else printf("| P%d ", gantt[i].pid);
    }
    printf("|\n%d", count ? gantt[0].start : 0);
    for (int i = 0; i < count; i++) printf("%7d", gantt[i].end);
    printf("\n");
}

void calculateAndPrint(Process p[], int n, const char *name,
                       Segment gantt[], int count, Result *result) {
    double totalW = 0, totalT = 0;
    printf("\n%s Results\n", name);
    printf("PID\tArrival\tBurst\tPriority\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        totalW += p[i].waiting;
        totalT += p[i].turnaround;
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
               p[i].waiting, p[i].turnaround);
    }
    result->avg_wait = totalW / n;
    result->avg_turnaround = totalT / n;
    printf("Average waiting time: %.2f\n", result->avg_wait);
    printf("Average turnaround time: %.2f\n", result->avg_turnaround);
    printGantt(gantt, count);
}

void fcfs(Process original[], int n, Result *r) {
    Process p[MAX];
    Segment g[MAX_SEGMENTS];
    int count = 0, time = 0;
    copyProcesses(p, original, n);

    /* Sort by arrival time, then process ID. */
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j].arrival < p[i].arrival ||
                (p[j].arrival == p[i].arrival && p[j].pid < p[i].pid)) {
                Process t = p[i]; p[i] = p[j]; p[j] = t;
            }

    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival) {
            addSegment(g, &count, 0, time, p[i].arrival);
            time = p[i].arrival;
        }
        int start = time;
        time += p[i].burst;
        addSegment(g, &count, p[i].pid, start, time);
        p[i].completion = time;
    }
    strcpy(r->name, "FCFS");
    calculateAndPrint(p, n, "FCFS", g, count, r);
}

void sjf(Process original[], int n, Result *r) {
    Process p[MAX];
    Segment g[MAX_SEGMENTS];
    int done[MAX] = {0}, count = 0, completed = 0, time = 0;
    copyProcesses(p, original, n);

    while (completed < n) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                if (best == -1 || p[i].burst < p[best].burst ||
                    (p[i].burst == p[best].burst && p[i].arrival < p[best].arrival))
                    best = i;
            }
        }
        if (best == -1) {
            int next = -1;
            for (int i = 0; i < n; i++)
                if (!done[i] && (next == -1 || p[i].arrival < p[next].arrival))
                    next = i;
            addSegment(g, &count, 0, time, p[next].arrival);
            time = p[next].arrival;
            continue;
        }
        int start = time;
        time += p[best].burst;
        addSegment(g, &count, p[best].pid, start, time);
        p[best].completion = time;
        done[best] = 1;
        completed++;
    }
    strcpy(r->name, "SJF");
    calculateAndPrint(p, n, "SJF (Non-preemptive)", g, count, r);
}

void roundRobin(Process original[], int n, int quantum, Result *r) {
    Process p[MAX];
    Segment g[MAX_SEGMENTS];
    int queue[MAX * MAX_SEGMENTS > 100000 ? 100000 : MAX * MAX_SEGMENTS];
    int inQueue[MAX] = {0}, front = 0, rear = 0, count = 0;
    int completed = 0, time = 0;
    copyProcesses(p, original, n);

    /* Start at the earliest arrival time. */
    int earliest = p[0].arrival;
    for (int i = 1; i < n; i++) if (p[i].arrival < earliest) earliest = p[i].arrival;
    time = earliest;

    while (completed < n) {
        for (int i = 0; i < n; i++)
            if (!inQueue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                queue[rear++] = i; inQueue[i] = 1;
            }

        if (front == rear) {
            int next = -1;
            for (int i = 0; i < n; i++)
                if (p[i].remaining > 0 && (next == -1 || p[i].arrival < p[next].arrival))
                    next = i;
            if (next == -1) break;
            addSegment(g, &count, 0, time, p[next].arrival);
            time = p[next].arrival;
            continue;
        }

        int idx = queue[front++];
        int run = p[idx].remaining < quantum ? p[idx].remaining : quantum;
        int start = time;
        time += run;
        p[idx].remaining -= run;
        addSegment(g, &count, p[idx].pid, start, time);

        /* Newly arrived processes enter before the current process is requeued. */
        for (int i = 0; i < n; i++)
            if (!inQueue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                queue[rear++] = i; inQueue[i] = 1;
            }

        if (p[idx].remaining > 0) {
            queue[rear++] = idx;
        } else {
            p[idx].completion = time;
            completed++;
        }
    }

    strcpy(r->name, "Round Robin");
    calculateAndPrint(p, n, "Round Robin", g, count, r);
}

void priorityScheduling(Process original[], int n, Result *r) {
    Process p[MAX];
    Segment g[MAX_SEGMENTS];
    int done[MAX] = {0}, count = 0, completed = 0, time = 0;
    copyProcesses(p, original, n);

    while (completed < n) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                /* Smaller priority number means higher priority. */
                if (best == -1 || p[i].priority < p[best].priority ||
                    (p[i].priority == p[best].priority && p[i].arrival < p[best].arrival))
                    best = i;
            }
        }
        if (best == -1) {
            int next = -1;
            for (int i = 0; i < n; i++)
                if (!done[i] && (next == -1 || p[i].arrival < p[next].arrival))
                    next = i;
            addSegment(g, &count, 0, time, p[next].arrival);
            time = p[next].arrival;
            continue;
        }
        int start = time;
        time += p[best].burst;
        addSegment(g, &count, p[best].pid, start, time);
        p[best].completion = time;
        done[best] = 1;
        completed++;
    }
    strcpy(r->name, "Priority");
    calculateAndPrint(p, n, "Priority (Non-preemptive)", g, count, r);
}

int main(void) {
    Process p[MAX];
    Result results[4];
    int n, quantum;

    printf("CPU SCHEDULING SIMULATOR\n");
    printf("Enter number of processes (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess P%d\n", p[i].pid);
        printf("Arrival time: ");
        if (scanf("%d", &p[i].arrival) != 1 || p[i].arrival < 0) return 1;
        printf("Burst time: ");
        if (scanf("%d", &p[i].burst) != 1 || p[i].burst <= 0) return 1;
        printf("Priority (smaller number = higher priority): ");
        if (scanf("%d", &p[i].priority) != 1) return 1;
    }

    printf("\nEnter Round Robin time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum <= 0) {
        printf("Invalid time quantum.\n");
        return 1;
    }

    printf("\n========== ALGORITHM RESULTS ==========\n");
    fcfs(p, n, &results[0]);
    sjf(p, n, &results[1]);
    roundRobin(p, n, quantum, &results[2]);
    priorityScheduling(p, n, &results[3]);

    printf("\n========== ALGORITHM COMPARISON ==========\n");
    printf("%-15s %-20s %-22s\n", "Algorithm", "Avg Waiting Time", "Avg Turnaround Time");
    for (int i = 0; i < 4; i++)
        printf("%-15s %-20.2f %-22.2f\n", results[i].name,
               results[i].avg_wait, results[i].avg_turnaround);

    printf("\nNote: SJF and Priority are non-preemptive. Smaller priority value means higher priority.\n");
    return 0;
}
