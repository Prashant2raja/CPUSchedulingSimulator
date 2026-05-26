/*
 * CPU SCHEDULING SIMULATOR
 * Simple implementation of 3 scheduling algorithms
 * 1. FCFS (First Come First Served)
 * 2. SJF (Shortest Job First)
 * 3. Round Robin
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Process structure to store process information
typedef struct {
    int pid;                // Process ID
    int arrival_time;       // When process arrives
    int burst_time;         // How long it needs CPU
    int completion_time;    // When it finishes
    int turnaround_time;    // completion_time - arrival_time
    int waiting_time;       // turnaround_time - burst_time
} Process;

// Function declarations
void input_processes(Process *p, int n);
void fcfs(Process *p, int n);
void sjf(Process *p, int n);
void round_robin(Process *p, int n, int quantum);
void calculate_times(Process *p, int n);
void print_results(Process *p, int n, char *name);
void print_table(Process *p, int n);
int cmp_pid(const void *a, const void *b);
int cmp_arrival(const void *a, const void *b);

// Main program
int main() {
    int choice, n, quantum;
    Process *processes = NULL;

    printf("\n===== CPU SCHEDULING SIMULATOR =====\n");
    printf("Choice: 1=FCFS, 2=SJF, 3=Round Robin, 4=Exit\n\n");

    // Input number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid! Number must be > 0\n");
        return 1;
    }

    // Allocate memory
    processes = (Process *)malloc(n * sizeof(Process));
    if (processes == NULL) {
        printf("Memory error!\n");
        return 1;
    }

    // Input process details
    input_processes(processes, n);

    // Menu
    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. FCFS Scheduling\n");
        printf("2. SJF Scheduling\n");
        printf("3. Round Robin\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        Process *temp;

        switch (choice) {
            case 1:
                // Make copy and run FCFS
                temp = (Process *)malloc(n * sizeof(Process));
                memcpy(temp, processes, n * sizeof(Process));
                fcfs(temp, n);
                print_results(temp, n, "FCFS");
                free(temp);
                break;

            case 2:
                // Make copy and run SJF
                temp = (Process *)malloc(n * sizeof(Process));
                memcpy(temp, processes, n * sizeof(Process));
                sjf(temp, n);
                print_results(temp, n, "SJF");
                free(temp);
                break;

            case 3:
                // Make copy and run Round Robin
                temp = (Process *)malloc(n * sizeof(Process));
                memcpy(temp, processes, n * sizeof(Process));
                printf("Enter time quantum: ");
                scanf("%d", &quantum);
                if (quantum <= 0) {
                    printf("Invalid!\n");
                    free(temp);
                    break;
                }
                round_robin(temp, n, quantum);
                print_results(temp, n, "Round Robin");
                free(temp);
                break;

            case 4:
                printf("Exiting...\n\n");
                free(processes);
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

// Input process details from user
void input_processes(Process *p, int n) {
    printf("\nEnter process details:\n");
    printf("(Arrival Time = when process comes, Burst Time = how long it runs)\n\n");

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Process P%d:\n", i + 1);
        printf("  Arrival Time: ");
        scanf("%d", &p[i].arrival_time);
        printf("  Burst Time: ");
        scanf("%d", &p[i].burst_time);
        printf("\n");
    }
}

// Print process table
void print_table(Process *p, int n) {
    printf("\nPID | Arrival | Burst | Completion | Turnaround | Waiting\n");
    printf("----|---------|-------|------------|------------|--------\n");
    
    for (int i = 0; i < n; i++) {
        printf(" %d  |    %d    |   %d   |     %d      |     %d      |    %d\n",
               p[i].pid, p[i].arrival_time, p[i].burst_time,
               p[i].completion_time, p[i].turnaround_time, p[i].waiting_time);
    }
}

// Print results with statistics
void print_results(Process *p, int n, char *name) {
    // Sort by PID for display
    qsort(p, n, sizeof(Process), cmp_pid);

    printf("\n===== %s =====\n", name);
    print_table(p, n);

    // Calculate averages
    float avg_wait = 0, avg_turn = 0;
    for (int i = 0; i < n; i++) {
        avg_wait += p[i].waiting_time;
        avg_turn += p[i].turnaround_time;
    }
    avg_wait /= n;
    avg_turn /= n;

    printf("\nAverage Waiting Time: %.2f\n", avg_wait);
    printf("Average Turnaround Time: %.2f\n", avg_turn);
}

// FCFS - First Come First Served
// Simple: Execute processes in order of arrival
// Lowest burst time process → Highest burst time process
void fcfs(Process *p, int n) {
    // Sort by arrival time
    qsort(p, n, sizeof(Process), cmp_arrival);

    int time = 0;

    for (int i = 0; i < n; i++) {
        // If CPU idle, wait for process to arrive
        if (time < p[i].arrival_time) {
            time = p[i].arrival_time;
        }
        
        // Execute process
        time += p[i].burst_time;
        p[i].completion_time = time;
    }

    calculate_times(p, n);
}

// SJF - Shortest Job First
// Select process with minimum burst time among available
// Minimizes average waiting time
void sjf(Process *p, int n) {
    qsort(p, n, sizeof(Process), cmp_arrival);

    int time = 0;
    int done[100] = {0};  // Track completed processes

    for (int i = 0; i < n; i++) {
        int min_burst = 9999;
        int min_idx = -1;

        // Find process with minimum burst time that has arrived
        for (int j = 0; j < n; j++) {
            if (!done[j] && p[j].arrival_time <= time && p[j].burst_time < min_burst) {
                min_burst = p[j].burst_time;
                min_idx = j;
            }
        }

        // If no process available, move time forward
        if (min_idx == -1) {
            for (int j = 0; j < n; j++) {
                if (!done[j] && p[j].arrival_time > time) {
                    time = p[j].arrival_time;
                    i--;
                    break;
                }
            }
            continue;
        }

        // Execute selected process
        time += p[min_idx].burst_time;
        p[min_idx].completion_time = time;
        done[min_idx] = 1;
    }

    calculate_times(p, n);
}

// Round Robin - Fair scheduling
// Each process gets time quantum to run
// If not done, goes to back of queue
void round_robin(Process *p, int n, int quantum) {
    qsort(p, n, sizeof(Process), cmp_arrival);

    int remaining[100];
    int done[100] = {0};
    
    // Copy burst times to remaining
    for (int i = 0; i < n; i++) {
        remaining[i] = p[i].burst_time;
    }

    int time = 0;
    int completed = 0;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival_time <= time && remaining[i] > 0) {
                // Execute for quantum time
                int exec_time = (remaining[i] > quantum) ? quantum : remaining[i];
                time += exec_time;
                remaining[i] -= exec_time;

                if (remaining[i] == 0) {
                    p[i].completion_time = time;
                    done[i] = 1;
                    completed++;
                }
            }
        }
    }

    calculate_times(p, n);
}

// Calculate turnaround and waiting times
void calculate_times(Process *p, int n) {
    for (int i = 0; i < n; i++) {
        // Turnaround Time = Completion Time - Arrival Time
        p[i].turnaround_time = p[i].completion_time - p[i].arrival_time;
        // Waiting Time = Turnaround Time - Burst Time
        p[i].waiting_time = p[i].turnaround_time - p[i].burst_time;
    }
}

// Compare by process ID
int cmp_pid(const void *a, const void *b) {
    return ((Process *)a)->pid - ((Process *)b)->pid;
}

// Compare by arrival time
int cmp_arrival(const void *a, const void *b) {
    return ((Process *)a)->arrival_time - ((Process *)b)->arrival_time;
}

// END OF PROGRAM
