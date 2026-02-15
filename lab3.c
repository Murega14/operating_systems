#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
/*
============================================================
CPU SCHEDULING: SJF (NON-PREEMPTIVE) & ROUND ROBIN
============================================================
Algorithms Implemented:
1. SJF (Shortest Job First) - Non-preemptive
2. Round Robin - Preemptive
3. FCFS (First Come First Served) - Non-preemptive
Input Required:
- Arrival Time (when process arrives)
- Burst Time (CPU time needed)
Output Calculated:
- Waiting Time for each process
- Turnaround Time for each process
- Average Waiting Time
- Average Turnaround Time
============================================================
*/
#define MAX_PROCESSES 5 // Maximum number of processes
// Process structure - only stores necessary information
typedef struct {
 int pid; // Process ID (1, 2, 3...)
 int arrival; // Arrival Time
 int burst; // Burst Time (total CPU time needed)
 int remaining; // Remaining time (for Round Robin)
 int completion; // Completion Time
 int turnaround; // Turnaround Time
 int waiting; // Waiting Time
 bool completed; // Completion flag
} Process;
// Function prototypes
void inputProcesses(Process p[], int *n);
void sjfNonPreemptive(Process p[], int n);
void roundRobin(Process p[], int n, int quantum);
void fcfs(Process p[], int n);
void printResults(Process p[], int n, const char* algorithm);
void resetProcesses(Process p[], int n);
int main() {
 Process processes[MAX_PROCESSES];
 int n = 0;
 int choice;
 int quantum;

 printf("\nCPU SCHEDULING ALGORITHMS\n");
 printf("==========================\n\n\n");


 do {
 printf("======= MAIN MENU =========\n");
 printf("1. Number of Processes (Max %d)\n", MAX_PROCESSES);
 printf("2. Shortest Job First (Non-preemptive)\n");
 printf("3. Round Robin\n");
 printf("4. First Come First Served\n");
 printf("5. Exit\n");
 printf("Enter choice: ");
 scanf("%d", &choice);

 switch(choice) {
 case 1:
 inputProcesses(processes, &n);
 break;

 case 2:
 if(n == 0) {
 printf("Error: No processes entered!\n");
 break;
 }
 resetProcesses(processes, n);
 sjfNonPreemptive(processes, n);
 break;

 case 3:
 if(n == 0) {
 printf("Error: No processes entered!\n");
 break;
 }
 printf("Enter time quantum: ");
 scanf("%d", &quantum);
 resetProcesses(processes, n);
 roundRobin(processes, n, quantum);
 break;

 case 4:
 if (n == 0) {
 printf("Error: No processes entered!\n");
 break;
 }
 resetProcesses(processes, n);
 fcfs(processes, n);
 break;

 case 5:
 printf("Exiting Progeam.\n");
 break;

 default:
 printf("Invalid choice!\n");
 }
 } while(choice != 5);

 return 0;
}
/*
Get process details from user
Only asks for arrival time and burst time
*/
void inputProcesses(Process p[], int *n) {
 printf("\nEnter number of processes (max %d): ", MAX_PROCESSES);
 scanf("%d", n);

 if(*n > MAX_PROCESSES) {
 printf("Maximum %d processes allowed.\n", MAX_PROCESSES);
 *n = MAX_PROCESSES;
 }

 printf("\nEnter process details:\n");
 for(int i = 0; i < *n; i++) {
 printf("\nProcess %d:\n", i+1);
 p[i].pid = i + 1; // Assign ID

 printf(" Arrival Time: ");
 scanf("%d", &p[i].arrival);

 printf(" Burst Time: ");
 scanf("%d", &p[i].burst);

 // Initialize other fields
 p[i].remaining = p[i].burst;
 p[i].completion = 0;
 p[i].turnaround = 0;
 p[i].waiting = 0;
 p[i].completed = false;
 }

 printf("\nProcesses entered successfully!\n\n\n\n");
}
/*
Reset all processes to initial state
Called before running each algorithm
*/
void resetProcesses(Process p[], int n) {
 for(int i = 0; i < n; i++) {
 p[i].remaining = p[i].burst;
 p[i].completion = 0;
 p[i].turnaround = 0;
 p[i].waiting = 0;
 p[i].completed = false;
 }
}
/*
SJF (Shortest Job First) - Non-preemptive Algorithm
1. At each time, select the shortest job among arrived processes
2. Execute it to completion (no preemption)
3. Calculate metrics after completion
*/
void sjfNonPreemptive(Process p[], int n) {
 printf("\n========================================\n");
 printf("SJF (SHORTEST JOB FIRST) - NON-PREEMPTIVE\n");
 printf("========================================\n");

 int time = 0; // Current simulation time
 int completed = 0; // Number of completed processes
 float total_wt = 0; // Total waiting time
 float total_tat = 0; // Total turnaround time

 printf("\nExecution Timeline:\n");
 printf("------------------\n");

 while(completed < n) {
 int shortest = -1; // Index of shortest job
 int shortest_burst = INT_MAX; // Value of shortest burst

 // Find shortest job among arrived and not completed processes
 for(int i = 0; i < n; i++) {
 if(!p[i].completed && // Not completed
 p[i].arrival <= time && // Has arrived
 p[i].burst < shortest_burst) { // Shorter than current shortest
 shortest_burst = p[i].burst;
 shortest = i;
 }
 }

 // If no process found, CPU is idle
 if(shortest == -1) {
 printf("Time %d: CPU Idle\n", time);
 time++; // Advance time
 }
 // Execute the shortest job
 else {
 printf("Time %d-%d: Process P%d (Burst: %d)\n",
 time, time + p[shortest].burst,
 p[shortest].pid, p[shortest].burst);

 // Update completion time
 p[shortest].completion = time + p[shortest].burst;

 // Calculate turnaround time (total time in system)
 p[shortest].turnaround = p[shortest].completion - p[shortest].arrival;

 // Calculate waiting time (time spent waiting)
 p[shortest].waiting = p[shortest].turnaround - p[shortest].burst;
 
 // Mark as completed
 p[shortest].completed = true;

 // Update totals for averages
 total_wt += p[shortest].waiting;
 total_tat += p[shortest].turnaround;

 // Move time forward to completion of this process
 time = p[shortest].completion;

 // Increment completed count
 completed++;
 }
 }

 // Display results
 printResults(p, n, "SJF NON-PREEMPTIVE");
 printf("Average Waiting Time: %.2f\n", total_wt / n);
 printf("Average Turnaround Time: %.2f\n", total_tat / n);
}
/*
Round Robin Algorithm with time quantum
1. Processes execute in circular order
2. Each gets quantum time units
3. If not completed, goes back to queue
4. Continues until all processes complete
*/
void roundRobin(Process p[], int n, int quantum) {
 printf("\n========================================\n");
 printf("ROUND ROBIN (Quantum = %d)\n", quantum);
 printf("========================================\n");

 int time = 0; // Current simulation time
 int completed = 0; // Number of completed processes
 float total_wt = 0; // Total waiting time
 float total_tat = 0; // Total turnaround time

 printf("\nExecution Timeline:\n");
 printf("------------------\n");

 // Simple implementation without explicit queue
 // We'll iterate through processes in round-robin fashion

 while(completed < n) {
 bool executed = false; // Track if any process executed

 // Go through all processes in order
 for(int i = 0; i < n; i++) {
 // Check if process has arrived and not completed
 if(p[i].remaining > 0 && p[i].arrival <= time) {
 executed = true;

 // Determine execution time (quantum or remaining, whichever smaller)
 int exec_time = (p[i].remaining < quantum) ?
 p[i].remaining : quantum;

 printf("Time %d-%d: Process P%d (%d units, Remaining: %d)\n",
 time, time + exec_time,
 p[i].pid, exec_time, p[i].remaining - exec_time);

 // Execute the process
 p[i].remaining -= exec_time;
 time += exec_time;

 // Check if process completed
 if(p[i].remaining == 0) {
 p[i].completion = time;
 p[i].turnaround = p[i].completion - p[i].arrival;
 p[i].waiting = p[i].turnaround - p[i].burst;
 completed++;

 // Update totals
 total_wt += p[i].waiting;
 total_tat += p[i].turnaround;
 }
 }
 }

 // If no process executed at this time, advance time
 if(!executed) {
 printf("Time %d: CPU Idle\n", time);
 time++;
 }
 }

 // Display results
 printResults(p, n, "ROUND ROBIN");
 printf("Average Waiting Time: %.2f\n", total_wt / n);
 printf("Average Turnaround Time: %.2f\n\n\n\n\n", total_tat / n);

}

/*
FCFS (First Come First Served) Algorithim
1. Processes execute in the order they arrive
2. First process to arrive is executed first
3. Non-preemptive - each process runs to completion
*/
void fcfs(Process p[], int n) {
 printf("\n========================================\n");
 printf("FCFS (FIRST COME FIRST SERVED)\n");
 printf("========================================\n");

 int time = 0; // current simulation time
 int completed = 0; // number of completed processes
 float total_wt = 0; // total waiting time
 float total_tat = 0; // total turn around time
 
 printf("\nExecution Timeline:\n");
 printf("------------------\n");
 
 while(completed < n) {
 int earliest = -1; //index of earliest arrived process
 int earliest_arrival = INT_MAX; // earliest arrival time

 for(int i = 0; i < n; i++) {
 if(!p[i].completed && p[i].arrival <= time && p[i].arrival < earliest_arrival) {
 earliest_arrival = p[i].arrival;
 earliest = i;
 }
 }

 if (earliest == -1) {
 printf("Time %d: CPU Idle\n", time);
 time++;
 }
 else {
 printf("Time %d-%d: Process P%d (Burst: %d)\n", time, time + p[earliest].burst, p[earliest].pid, p[earliest].burst);
 
 //update completion time
 p[earliest].completion = time + p[earliest].burst;

 //calculate turnaround time
 p[earliest].turnaround = p[earliest].completion - p[earliest].arrival;

 //calculate waiting time
 p[earliest].waiting = p[earliest].turnaround - p[earliest].burst;

 //mark the process as completed
 p[earliest].completed = true;

 //update the averages
 total_tat += p[earliest].turnaround;
 total_wt += p[earliest].waiting;

 time = p[earliest].completion;

 //increast completed count
 completed++;
 }
 }

 // Display results
 printResults(p, n, "FCFS");
 printf("Average Waiting Time: %.2f\n", total_wt / n);
 printf("Average Turnaround Time: %.2f\n\n\n\n\n", total_tat / n);

}


/*
Display results in a clean table format
Shows all calculated metrics for each process
*/
void printResults(Process p[], int n, const char* algorithm) {
 printf("\n\n%s RESULTS\n", algorithm);
 printf("========================================\n");

 printf("\n+-----+-----+-----+-----+-----+-----+\n");
 printf("| PID | AT | BT | CT | TAT | WT |\n");
 printf("+-----+-----+-----+-----+-----+-----+\n");

 for(int i = 0; i < n; i++) {
 printf("| P%-2d | %3d | %3d | %3d | %3d | %3d |\n",
 p[i].pid,
 p[i].arrival,
 p[i].burst,
 p[i].completion,
 p[i].turnaround,
 p[i].waiting);
 }
 printf("+-----+-----+-----+-----+-----+-----+\n");
}