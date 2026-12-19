/*
 *      Name: Beerkamal Bhagal
 *      Student ID: 221327291
 *      File: schedule_priority_rr.c
 *      Purpose: This file contains the implementation of the Priority Round Robin scheduling algorithm.
 *      Used the Round Robin algorithm as a base and modified it to implement the Priority Round Robin algorithm.
 *      AI Disclosure: Used AI to help remove redundant code in the schedule function. I had originally kept te dequeue function from the round robin algorithm, 
        but AI suggested moving it into a while loop in the schedule function so that it is more clear in writing the removal logic for the highest priority task.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

#define MAX_TASKS 1000
static Task *tasks[MAX_TASKS];              //tasks[i] is the task with tid i
static int originalBurstTimes[MAX_TASKS];   // original burst of each task
static int taskCount = 0;                   // number of tasks that have been added
static struct node *queueHead = NULL;       // front of the ready queue
static struct node *queueTail = NULL;       // back of the ready queue

/* Adds a node to the back of the queue */
static void enqueue(struct node *n) {
    n->next = NULL;             // the new last node will point to NULL
    if (queueTail == NULL) {    // if the queue is empty
        queueHead = n;          // n is the front of the queue  
        queueTail = n;          // n is also the back of the queue 
    } else {                    
        queueTail->next = n;    // link the current last node to the new node
        queueTail = n;          // update the tail to be the new node   
    }
}

/*
    This function is called by driver.c
    It builds a task and stores it in the tasks array by its incremental position
*/
void add(char *name, int priority, int burst) {
    if (taskCount >= MAX_TASKS) {
        fprintf(stderr, "Error: Maximum number of tasks reached.\n");
        return;
    }
    
    Task *newTask = malloc(sizeof(Task));
    newTask->name = strdup(name);   // copy of the name string
    newTask->priority = priority;   // priority stored
    newTask->burst = burst;         // burst time
    newTask->tid = taskCount;       // assign a unique task ID
     
    tasks[taskCount] = newTask;             // add the new task to the tasks array
    originalBurstTimes[taskCount] = burst;  // stores the original burst time
    taskCount++;

    struct node *newNode = malloc(sizeof(struct node)); // create a new node for the queue
    newNode->task = newTask;       // store the task in the node
    newNode->next = NULL;          // the new node will be the last node, so it points to NULL
    enqueue(newNode);              // add the new node to the end of the queue
}

/* 
    Finds the task with the highest priority in the queue.
    If multiple tasks have the same highest priority, it returns the first one found. 
*/
static int findHighestPriority(){
    int chosenTask = -1;              // indicates no task has been chosen yet
    struct node *current = queueHead; // start from the front of the queue
    
    while (current != NULL) {
    if (chosenTask == -1 || current->task->priority > tasks[chosenTask]->priority) {
            chosenTask = current->task->tid; // choose the task with the highest priority
        }
        current = current->next;    // move to the next node in the queue
    }
    return chosenTask;
}

void schedule() {
    int currTime = 0;           // current time in the scheduling process
    int startTime[MAX_TASKS];   // start time of each task
    int finishTime[MAX_TASKS];  // finish time of each task

    for (int i = 0; i < taskCount; i++) {
        startTime[i] = -1;      // initialize start times to -1 (not started)
        finishTime[i] = -1;     // initialize finish times to -1 (not finished)
    }

    // Loop until all tasks are finished
    while (queueHead != NULL) {
        int chosenTask = findHighestPriority();
        struct node *prev = NULL;           // to keep track of the previous node in the queue
        struct node *current = queueHead;   // start from the front of the queue
        
        while (current != NULL && current->task->tid != chosenTask) {
            prev = current;
            current = current->next;
        }
      
        if (prev == NULL) {
            queueHead = current->next;      // remove the node from the front of the queue
        } else {
            prev->next = current->next;     // remove the node from the middle or end of the queue
        }
        
        if (queueTail == current) {
            queueTail = prev;               // update the tail if we removed the last node
        }
      
        current->next = NULL;               // the dequeued node should not point to any other node
        Task *t = current->task;            // get the task from the node
        
        if (startTime[t->tid] == -1) {
            startTime[t->tid] = currTime;   // record the start time of the task
        }
            
        int slice = t->burst;               // by default, run the task for its remaining burst time

        /* Check whether another task with the same priority is waiting */
        int samePriorityWaiting = 0;        // 0 indicates no other task with same priority is found
        struct node *check = queueHead;

        while (check != NULL) {
            if (check->task->priority == t->priority) {
                samePriorityWaiting = 1;    // found another task with the same priority
                break;                      // stops searching once we find one
            }
            check = check->next;
        }

        /* Use Round Robin only when another task has the same priority */
        if (samePriorityWaiting && slice > QUANTUM) {
            slice = QUANTUM;
        }

        run(t, slice);               // run the task for the determined time slice
       
        t->burst -= slice;           // decrement the remaining burst time of the task
        currTime += slice;           // increment current time by the time slice

        // Check if the task is finished or requires another round
        if (t->burst == 0) {
            finishTime[t->tid] = currTime;  // record the finish time of the task
            tasks[t->tid] = NULL;           // mark the task as finished
            
            free(t->name);                  // free the name string
            free(t);                        // free the task structure
            free(current);                  // free the node structure
        
        } else {
            enqueue(current);               // if the task is not finished, put it back in the queue
        }
        
    }

    // arrival time = 0
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    double totalResponseTime = 0;

    for (int i = 0; i < taskCount; i++) {
        // Formula: (finish-burst-arrival)
        int waitingTime = finishTime[i] - originalBurstTimes[i]; // total time waiting 
        // Formula: (finish-arrival)
        int turnaroundTime = finishTime[i];                      // time from arrival to finish
        // Formula: (first-arrival)
        int responseTime = startTime[i];                         // time until the task first runs

        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;
        totalResponseTime += responseTime;
    }

    printf("\nAverage waiting time = %.2f\n", totalWaitingTime / taskCount);
    printf("Average turnaround time = %.2f\n", totalTurnaroundTime / taskCount);
    printf("Average response time = %.2f\n", totalResponseTime / taskCount);
}
