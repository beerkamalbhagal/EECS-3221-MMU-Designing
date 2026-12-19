CPU Scheduling Algorithms

A CPU scheduling simulator implemented in C for EECS 3221 – Operating System Fundamentals (Project 1).

This project implements five CPU scheduling algorithms and evaluates their performance using average waiting time, turnaround time, and response time.

Scheduling Algorithms
FCFS: First-Come, First-Served
SJF: Shortest Job First (Non-preemptive)
Priority: Non-preemptive Priority Scheduling
RR: Round-Robin (10 ms time quantum)
Priority RR: Priority Scheduling with Round-Robin for tasks of equal priority (10 ms time quantum)
Requirements
GCC compiler
GNU Make
Build and Run

Clone the repository:

bash
git clone https://github.com/beerkamalbhagal/EECS-3221-CPU-Scheduling.git
cd EECS-3221-CPU-Scheduling


Build and run an individual scheduling algorithm:

FCFS
bash
make fcfs
./fcfs schedule.txt

SJF
bash
make sjf
./sjf schedule.txt

Priority Scheduling
bash
make priority
./priority schedule.txt

Round-Robin
bash
make rr
./rr schedule.txt

Priority Round-Robin
bash
make priority_rr
./priority_rr schedule.txt

Input Format

Tasks are defined in schedule.txt using the following format:

text
[Task Name], [Priority], [CPU Burst]


Example:

text
T1, 4, 20
T2, 2, 25
T3, 3, 25
T4, 3, 15
T5, 10, 10


All tasks are assumed to arrive at time 0. Priorities range from 1 to 10, with higher numeric values representing higher priorities.

Performance Metrics

The simulator calculates:

Waiting Time: Total time spent waiting in the ready queue.
Turnaround Time: Total time from arrival to completion.
Response Time: Time from arrival until first execution.
Testing

The repository includes reference output files and a grading script for testing the implementations.

Run the grading script:

bash
chmod +x grader_student.sh
./grader_student.sh

Cleaning Build Files

To remove compiled files and rebuild from scratch:

bash
make clean
make fcfs


Compiled object files (.o) and executables are excluded from version control using .gitignore.

Course: EECS 3221 – Operating System Fundamentals
Project: Project 1 – Simulating CPU Scheduling Algorithms
