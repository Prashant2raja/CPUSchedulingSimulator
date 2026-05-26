# CPU Scheduling Simulator

A comprehensive C program implementing three fundamental CPU scheduling algorithms used in operating systems.

---

## 📋 Table of Contents

1. [Overview](#overview)
2. [CPU Scheduling Concepts](#cpu-scheduling-concepts)
3. [Scheduling Algorithms](#scheduling-algorithms)
4. [Project Structure](#project-structure)
5. [Compilation & Execution](#compilation--execution)
6. [Input Specifications](#input-specifications)
7. [Output Format](#output-format)
8. [Example Usage](#example-usage)
9. [Performance Analysis](#performance-analysis)
10. [Code Structure](#code-structure)

---

## 🎯 Overview

This simulator demonstrates three essential CPU scheduling algorithms used by operating system kernels to manage process execution:

- **FCFS (First Come First Served)** - Simple, fair, but inefficient
- **SJF (Shortest Job First)** - Minimizes average waiting time
- **Round Robin** - Fair CPU distribution, prevents starvation

The program allows you to:
- Input process details (arrival time, burst time)
- Run scheduling simulations
- Compare algorithm performance
- Visualize execution timeline
- Calculate performance metrics

---

## 🧠 CPU Scheduling Concepts

### What is CPU Scheduling?

CPU scheduling is the process of deciding which process gets to use the CPU at any given time. The operating system scheduler must balance:

- **Fairness**: All processes get CPU time
- **Efficiency**: CPU utilization should be high
- **Response Time**: Users should not wait too long for results
- **Turnaround Time**: Total time from submission to completion

### Key Terminology

| Term | Definition | Formula |
|------|-----------|---------|
| **Arrival Time** | Time when process joins the ready queue | Input by user |
| **Burst Time** | CPU time required by the process | Input by user |
| **Completion Time** | Time when process finishes execution | Calculated |
| **Turnaround Time** | Total time in the system | Completion - Arrival |
| **Waiting Time** | Time spent waiting for CPU | Turnaround - Burst |
| **CPU Utilization** | % of time CPU is busy (not idle) | (Busy Time / Total Time) × 100 |
| **Throughput** | Number of processes completed per unit time | Processes / Total Time |

### Example Scenario

```
Process  Arrival Time  Burst Time
─────────────────────────────────
  P1         0            5
  P2         1            3
  P3         2            4
```

If we execute in order P1, P2, P3:
- P1: Completes at 5 (Waiting: 0)
- P2: Completes at 8 (Waiting: 4)
- P3: Completes at 12 (Waiting: 6)
- Average Waiting Time: 10/3 = 3.33

---

## 📊 Scheduling Algorithms

### 1. FCFS (First Come First Served)

**Algorithm:**
```
1. Sort processes by arrival time
2. Execute processes in arrival order
3. Each process runs to completion
4. Next process starts when previous finishes
```

**Visual Example:**
```
Timeline (Quantum = 1):

Process  Arrival  Burst
─────────────────────
P1         0       5
P2         1       3
P3         2       4

Execution:
P1 ━━━━━━━━━━
      P2 ━━━━━━
          P3 ━━━━━━━
0   5   8      12

Completion times: P1=5, P2=8, P3=12
Waiting times: P1=0, P2=4, P3=6
Average Waiting Time = 10/3 ≈ 3.33
```

**Characteristics:**
- ✅ Simple to implement
- ✅ Fair scheduling
- ❌ Convoy effect (short jobs wait for long jobs)
- ❌ Poor average waiting time
- ❌ Not suitable for interactive systems

**Time Complexity:**
- Algorithm: O(n²) - nested loops for finding next process
- Sorting: O(n log n)
- Overall: O(n²)

**Space Complexity:** O(1)

**Best For:**
- Batch processing systems
- Non-preemptive environments
- When fairness is priority

---

### 2. SJF (Shortest Job First - Non-preemptive)

**Algorithm:**
```
1. Sort processes by arrival time initially
2. Among available processes, select one with shortest burst time
3. Execute selected process to completion
4. If CPU is idle, wait for next process to arrive
5. Repeat until all processes complete
```

**Visual Example:**
```
Same processes as above:

Execution (SJF):
At time 0: P1 available (burst=5), execute P1
P1 ━━━━━━━━━━
      At time 5: P2,P3 available, P2 has shorter burst(3)
      P2 ━━━━━━
          At time 8: P3 available (burst=4)
          P3 ━━━━━━━
0   5   8      12

Completion times: P1=5, P2=8, P3=12
Waiting times: P1=0, P2=4, P3=6
Average Waiting Time = 10/3 ≈ 3.33

Note: In this case, same as FCFS because of arrival times.
Better results when processes arrive simultaneously.
```

**Characteristics:**
- ✅ Minimizes average waiting time (optimal for non-preemptive)
- ✅ Good for batch processing
- ❌ Long processes may starve (starvation risk)
- ❌ Requires knowing burst time in advance (not always possible)
- ❌ Prefers short jobs over long jobs

**Time Complexity:**
- Algorithm: O(n²) - for each of n processes, find minimum burst among remaining
- Overall: O(n²)

**Space Complexity:** O(n) - for tracking completed processes

**Best For:**
- Batch systems where burst time is known
- When minimizing average waiting time is critical
- Offline scheduling

---

### 3. Round Robin (RR)

**Algorithm:**
```
1. Sort processes by arrival time
2. Each process gets a fixed time quantum (slice)
3. If burst time > quantum:
   - Execute for quantum time units
   - Process goes to back of queue with reduced burst time
4. If burst time ≤ quantum:
   - Execute to completion
   - Process exits system
5. Repeat until all processes complete
```

**Visual Example:**
```
Same processes, Quantum = 2:

Process  Arrival  Burst
─────────────────────
P1         0       5
P2         1       3
P3         2       4

Execution Timeline:
P1(5) ══ (remaining: 3)
P2(3) ══ (remaining: 1)
P3(4) ══ (remaining: 2)
P1(3) ══ (remaining: 1)
P2(1) ═  (complete)
P3(2) ══ (complete)
P1(1) ═  (complete)

0  2  4  6  8  10 12

Timeline visualization:
|P1|P2|P3|P1|P2|P3|P1|
0  2  4  6  8  9 10 11

Completion times: P1=11, P2=9, P3=10
```

**Characteristics:**
- ✅ Fair scheduling - all processes get equal CPU time
- ✅ Prevents starvation - no process waits indefinitely
- ✅ Good response time for interactive systems
- ❌ Higher context switching overhead
- ❌ Performance depends on quantum size
- ❌ Worse average waiting time than SJF

**Time Complexity:**
- Algorithm: O(n²) - each process may run multiple times
- Overall: O(n²) with higher constant factor due to queue operations

**Space Complexity:** O(n) - for queue/tracking

**Quantum Size Effect:**
- **Large Quantum**: Approaches FCFS, more overhead
- **Small Quantum**: Too much context switching
- **Optimal**: Usually 10-100ms in modern systems

**Best For:**
- Time-sharing systems
- Interactive systems
- When fairness is important
- General-purpose operating systems

---

## 📈 Algorithm Comparison

| Criteria | FCFS | SJF | Round Robin |
|----------|------|-----|-------------|
| Average Waiting Time | Medium-High | Low (Optimal) | Medium |
| Fairness | High | Low | High |
| Simplicity | Very High | High | Medium |
| Starvation Risk | None | Yes (Long jobs) | None |
| Context Switches | 1 per process | 1 per process | Many |
| Use Cases | Batch | Batch | Interactive |
| Implementation | Easy | Easy | Medium |
| Real Systems | No | No | Yes (with modifications) |

---

## 📁 Project Structure

```
Cpro/
├── scheduler.c        # Main implementation with all algorithms
├── README.md         # This documentation file
└── Compilation:
    gcc -o scheduler scheduler.c
```

### File Breakdown

**scheduler.c:**
- **Structures:** Process struct with timing fields
- **FCFS Function:** fcfs_scheduling()
- **SJF Function:** sjf_scheduling()
- **Round Robin Function:** round_robin_scheduling()
- **Utilities:** Input, display, calculation functions
- **Main:** Interactive menu system

---

## 🔨 Compilation & Execution

### Linux/MacOS/Unix

```bash
# Compile the program
gcc -o scheduler scheduler.c

# Run the program
./scheduler

# With debugging symbols
gcc -g -o scheduler scheduler.c

# With optimization
gcc -O2 -o scheduler scheduler.c
```

### Windows (MinGW)

```bash
# Compile with MinGW
gcc -o scheduler.exe scheduler.c

# Run
scheduler.exe
```

### Alternative Compilation with Warnings

```bash
# Strict compilation with warnings
gcc -Wall -Wextra -pedantic -o scheduler scheduler.c

# With additional debugging
gcc -g -Wall -Wextra -o scheduler scheduler.c
```

---

## 📥 Input Specifications

### Program Flow

```
1. User enters: Number of processes
   - Must be > 0
   
2. For each process, user enters:
   - Arrival Time: When process enters ready queue (≥ 0)
   - Burst Time: CPU time needed by process (> 0)
   
3. User selects algorithm:
   - Option 1: FCFS
   - Option 2: SJF
   - Option 3: Round Robin (also input time quantum)
   - Option 4: Compare all three
   - Option 5: Enter new processes
   - Option 6: Exit
```

### Input Example

```
Enter the number of processes: 3

Enter details for each process:

Process P1:
  Enter Arrival Time: 0
  Enter Burst Time: 5

Process P2:
  Enter Arrival Time: 1
  Enter Burst Time: 3

Process P3:
  Enter Arrival Time: 2
  Enter Burst Time: 4
```

### Constraints

- Number of processes: 1 - 1000
- Arrival Time: 0 - 9999
- Burst Time: 1 - 9999
- Time Quantum (RR): 1 - 9999

---

## 📤 Output Format

### Scheduling Results Table

```
FCFS
┌─────────┬───────────────┬────────────┬─────────────┬─────────────────┬──────────────┐
│ Process │ Arrival Time  │ Burst Time │ Completion  │ Turnaround Time │ Waiting Time │
├─────────┼───────────────┼────────────┼─────────────┼─────────────────┼──────────────┤
│   P1    │       0       │      5     │      5      │        5        │       0      │
│   P2    │       1       │      3     │      8      │        7        │       4      │
│   P3    │       2       │      4     │     12      │       10        │       6      │
└─────────┴───────────────┴────────────┴─────────────┴─────────────────┴──────────────┘

╔════════════════════════════════════════════════════════════╗
║                    STATISTICS                             ║
╠════════════════════════════════════════════════════════════╣
║  Average Waiting Time:       3.33 units                   ║
║  Average Turnaround Time:    7.33 units                   ║
╚════════════════════════════════════════════════════════════╝
```

### Execution Timeline

The program also displays real-time execution:

```
FCFS Scheduling Execution:
────────────────────────────────────────
▶ P1 starts at time 0 (Burst: 5 units)
  P1 completes at time 5
▶ P2 starts at time 1 (Burst: 3 units)
  P2 completes at time 8
▶ P3 starts at time 2 (Burst: 4 units)
  P3 completes at time 12
```

---

## 💡 Example Usage

### Scenario: Compare Three Algorithms

```
Enter the number of processes: 4

Process P1: Arrival=0, Burst=8
Process P2: Arrival=1, Burst=4
Process P3: Arrival=2, Burst=2
Process P4: Arrival=3, Burst=1

Select: 4 (Compare All Algorithms)

Output shows:
1. FCFS Results
2. SJF Results
3. Round Robin Results (Quantum=2)

Comparison allows analysis of which algorithm performs best.
```

### Key Observations

- **SJF** typically has the lowest average waiting time
- **FCFS** is simplest but may have high waiting times
- **Round Robin** provides fairness with moderate overhead

---

## 📊 Performance Analysis

### Metrics Calculated

1. **Completion Time:** When process finishes
   ```
   Completion Time = When CPU finishes executing process
   ```

2. **Turnaround Time:** Total system time
   ```
   Turnaround Time = Completion Time - Arrival Time
   ```

3. **Waiting Time:** Idle time in queue
   ```
   Waiting Time = Turnaround Time - Burst Time
   ```

4. **Average Waiting Time**
   ```
   AVG_WT = Sum of all Waiting Times / Number of Processes
   ```

5. **Average Turnaround Time**
   ```
   AVG_TAT = Sum of all Turnaround Times / Number of Processes
   ```

### Complexity Analysis

| Algorithm | Time | Space | Notes |
|-----------|------|-------|-------|
| FCFS | O(n²) | O(1) | Simple nested loop |
| SJF | O(n²) | O(n) | Selection for each process |
| RR | O(n²) | O(n) | Queue operations |

---

## 🏗️ Code Structure

### Main Components

#### 1. Data Structure
```c
typedef struct {
    int pid;                    // Process ID (1, 2, 3...)
    int arrival_time;          // When process arrives
    int burst_time;            // CPU time needed
    int completion_time;       // When process finishes
    int turnaround_time;       // completion - arrival
    int waiting_time;          // turnaround - burst
} Process;
```

#### 2. Core Functions

**Input Functions:**
- `get_process_input()` - Reads process details from user
- `display_processes()` - Shows process information in table

**Algorithm Functions:**
- `fcfs_scheduling()` - Implements FCFS algorithm
- `sjf_scheduling()` - Implements SJF algorithm
- `round_robin_scheduling()` - Implements Round Robin

**Calculation Functions:**
- `calculate_metrics()` - Computes turnaround and waiting times
- `display_results()` - Shows results with statistics

**Utility Functions:**
- `compare_by_pid()` - Sort comparator
- `compare_by_arrival()` - Sort by arrival time
- `compare_by_burst()` - Sort by burst time

#### 3. Algorithm Flow

**FCFS Flow:**
```
Input Processes
    ↓
Sort by Arrival Time
    ↓
For each process:
  Execute to completion
  Update completion time
    ↓
Calculate Metrics
    ↓
Display Results
```

**SJF Flow:**
```
Input Processes
    ↓
While not all processes complete:
  Find available processes
  Select one with minimum burst
  Execute to completion
  Update completion time
    ↓
Calculate Metrics
    ↓
Display Results
```

**Round Robin Flow:**
```
Input Processes & Quantum
    ↓
Sort by Arrival Time
    ↓
While not all processes complete:
  For each available process:
    Execute for min(burst, quantum)
    If burst remaining, queue again
    If done, record completion
    ↓
Calculate Metrics
    ↓
Display Results
```

---

## 🎓 Learning Outcomes

By studying this project, you'll understand:

1. **Operating System Concepts**
   - Process management
   - CPU scheduling fundamentals
   - Context switching
   - Queue management

2. **Algorithm Design**
   - Greedy algorithms (SJF)
   - Round-robin scheduling
   - FIFO queue operations
   - Algorithm comparison

3. **C Programming**
   - Structures and arrays
   - Dynamic memory allocation
   - qsort() and comparison functions
   - Modular code design

4. **Performance Analysis**
   - Time and space complexity
   - Metrics calculation
   - Algorithm comparison
   - Performance optimization

---

## 🔧 Customization Ideas

1. **Preemptive SJF:**
   - Add priority interruption
   - Allow process switching when shorter job arrives

2. **Priority Scheduling:**
   - Add priority field to Process
   - Select highest priority process

3. **Multilevel Queues:**
   - Separate queues by process type
   - Different scheduling for each queue

4. **Gantt Chart:**
   - Visual timeline of process execution
   - Block diagram output

5. **File I/O:**
   - Read processes from file
   - Save results to file

6. **Statistics:**
   - CPU utilization
   - Throughput
   - Context switch count

---

## 📝 Notes for Beginners

### Understanding the Code

1. **Process Structure:** Holds all information about a process
2. **Sorting:** qsort() rearranges processes by different criteria
3. **Memory Management:** malloc/free for dynamic allocation
4. **Comparison Functions:** Enable flexible sorting strategies
5. **Modular Design:** Each function does one specific task

### Common Mistakes to Avoid

1. **Integer Overflow:** Use appropriate data types
2. **Memory Leaks:** Always free allocated memory
3. **Array Bounds:** Check indices don't exceed limits
4. **Sorting Multiple Times:** Keep track of original process order
5. **Edge Cases:** Handle zero processes, negative times

### Debugging Tips

1. Add printf statements to trace execution
2. Check input values before processing
3. Verify calculation formulas
4. Test with simple inputs first
5. Compare results with manual calculations

---

## 📚 Additional Resources

### Concepts to Explore

- Preemptive vs Non-preemptive Scheduling
- Multi-level Feedback Queues
- Real-time Scheduling
- Process Synchronization
- Deadlock Handling

### Related Operating System Topics

- Process States and Transitions
- Memory Management
- I/O Scheduling
- Disk Scheduling Algorithms
- Thread Scheduling

---

## ✅ Checklist for Understanding

- [ ] Understand process terminology (arrival, burst, completion, etc.)
- [ ] Know FCFS algorithm and when it's used
- [ ] Understand SJF and why it minimizes waiting time
- [ ] Grasp Round Robin concept and quantum importance
- [ ] Calculate metrics manually for sample input
- [ ] Compile and run the program successfully
- [ ] Test with different inputs
- [ ] Compare results from three algorithms
- [ ] Understand code structure and functions
- [ ] Trace through algorithm execution

---

## 🎯 Summary

This CPU Scheduling Simulator provides a hands-on learning tool for understanding how operating systems manage process execution. By implementing three fundamental algorithms, students can:

- Visualize scheduling decisions
- Compare algorithm performance
- Understand trade-offs in scheduling
- Learn practical C programming
- Explore operating system concepts

Happy scheduling! 🚀

---

**Version:** 1.0
**Last Updated:** May 2026
**Author:** CPU Scheduler Project Team
