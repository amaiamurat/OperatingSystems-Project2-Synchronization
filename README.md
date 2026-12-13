# Operating Systems Projects: Process & Thread Synchronization

A collection of C programming projects developed using **Codio** as part of an Operating Systems course. This repository contains two projects completed across separate development sprints, focusing on inter-process communication (IPC), process synchronization, multithreading, and concurrent resource management.

## Repository Overview

This repository contains two independent projects:

| Sprint | Project | Primary Concepts |
|---|---|---|
| Part 1 | Solving an IPC Problem Using Semaphores | Shared memory, processes, semaphores, mutual exclusion |
| Part 2 | Thread Synchronization – Benschillibowl Restaurant | Pthreads, mutex locks, condition variables, monitors |

---

# Part 1: Solving an IPC Problem Using Semaphores

## Project Overview

This project implements the Poor Student – Dear Old Dad synchronization problem to demonstrate inter-process communication and mutual exclusion.

The program creates two independent processes: a parent process representing Dear Old Dad and a child process representing a Poor Student. Both processes access a shared `BankAccount` variable stored in shared memory.

Dear Old Dad randomly deposits money into the account, while the Poor Student randomly withdraws money. Both processes can independently check the account balance.

Because both processes access and modify the same shared variable, semaphores are implemented to prevent race conditions and ensure that only one process accesses the critical section at a time.

## Features

- **Inter-Process Communication:** Uses shared memory to exchange account information between parent and child processes.
- **Semaphore Synchronization:** Implements System V semaphores to enforce mutual exclusion.
- **Shared Bank Account:** Maintains a shared integer representing the account balance.
- **Concurrent Deposits and Withdrawals:** Simulates independent parent and child processes performing random financial transactions.
- **Randomized Execution:** Uses randomized sleep intervals and transaction decisions to simulate unpredictable process execution.
- **Race Condition Prevention:** Protects shared account operations through semaphore wait and signal operations.
- **Process Management:** Creates and manages parent and child processes using process-related system calls.
- **Resource Cleanup:** Detaches and removes shared memory resources and releases synchronization resources during termination.

## Process Behavior

**Dear Old Dad (Parent Process)**

- Sleeps for a random interval between 0 and 5 seconds.
- Checks the shared bank account balance.
- Randomly decides whether to deposit money.
- Deposits money when the balance is below $100 and the randomized conditions permit.
- Otherwise, reports the current balance or indicates that no money is available to deposit.

**Poor Student (Child Process)**

- Sleeps for a random interval between 0 and 5 seconds.
- Checks the shared bank account balance.
- Randomly decides whether to withdraw money.
- Withdraws money when the requested amount does not exceed the available balance.
- Reports insufficient funds when the requested withdrawal exceeds the balance.

## Synchronization Design

The shared bank account is a critical section because both processes can attempt to read and modify its value simultaneously.

Semaphores coordinate access to this shared resource through two operations:

- `sem_wait()` – Acquires the semaphore before accessing the critical section.
- `sem_post()` – Releases the semaphore after completing the operation.

This ensures mutual exclusion and prevents concurrent modifications from producing inconsistent account balances.

## Technologies & Concepts

- C
- Codio
- Linux / Unix environment
- System V semaphores
- Shared memory
- Process creation using `fork()`
- Inter-process communication (IPC)
- Mutual exclusion
- Race condition prevention
- Signal handling
- Dynamic memory and resource management

## Testing & Results

The implementation was tested using the provided reference executable, `ref_psdd`, and the course autograder.

<text weight="semibold" color="success">Autograder Result: 95/100</text>

| Evaluation Category | Score |
|---|---:|
| Correctness | 48/50 |
| Code Structure and Style | 24/25 |
| Synchronization and Concurrency | 23/25 |
| Extra Credit | 0/25 |

The implementation successfully created parent and child processes, synchronized access to shared memory, prevented apparent race conditions, and handled process termination and resource cleanup.

The extra credit extension for supporting Lovable Mom and multiple students was not implemented.

---

# Part 2: Thread Synchronization – Benschillibowl Restaurant

## Project Overview

This project simulates a restaurant environment in which customers and cooks operate concurrently as independent threads using the POSIX threads (pthreads) library.

Customers generate orders by randomly selecting items from the restaurant's menu. Cooks retrieve orders from a shared restaurant queue and fulfill them.

The restaurant maintains a dynamically allocated order queue with a limited capacity. Mutex locks and condition variables coordinate access to the shared queue, ensuring that customers and cooks can safely add and retrieve orders without causing race conditions.

The implementation uses monitor-style synchronization to manage access to shared resources and coordinate thread execution.

## Features

- **Multithreading:** Uses pthreads to execute multiple customer and cook threads concurrently.
- **Customer Simulation:** Creates customer threads that select menu items and submit orders.
- **Cook Simulation:** Creates cook threads that retrieve and fulfill customer orders.
- **Dynamic Order Queue:** Maintains a dynamically allocated queue of pending restaurant orders.
- **Mutex Synchronization:** Protects shared restaurant data and prevents simultaneous modifications.
- **Condition Variables:** Coordinates customer and cook activity when the order queue is full or empty.
- **Order Management:** Assigns sequential order numbers and tracks incoming and fulfilled orders.
- **Memory Management:** Dynamically allocates and deallocates order and restaurant resources.
- **Thread Coordination:** Uses `pthread_join()` to ensure all customer and cook threads finish before the restaurant closes.
- **Resource Cleanup:** Destroys synchronization primitives and releases allocated memory after execution.

## Restaurant Simulation

**Customers**

Each customer thread:

1. Dynamically allocates memory for an order.
2. Randomly selects an item from the restaurant menu.
3. Populates the order with the selected menu item and customer ID.
4. Adds the order to the restaurant's shared queue.
5. Waits when the queue reaches its maximum capacity until space becomes available.

**Cooks**

Each cook thread:

1. Retrieves an order from the restaurant's shared queue.
2. Waits when the queue is empty until a new order becomes available.
3. Fulfills valid orders.
4. Frees the memory allocated for completed orders.
5. Continues retrieving orders until no additional orders remain.

## Synchronization Design

The restaurant's order queue is a shared resource accessed by multiple customer and cook threads. Synchronization is necessary to prevent race conditions and ensure that orders are added and retrieved correctly.

The implementation uses mutex locks and condition variables to coordinate thread execution.

**Mutex Locks**

Mutex locks ensure that only one thread at a time can modify shared restaurant data, including the order queue and order counters.

**Condition Variables**

Two condition variables coordinate access to the bounded order queue:

- `can_add_orders` – Notifies waiting customers when space becomes available in the queue.
- `can_get_orders` – Notifies waiting cooks when new orders are available.

Threads wait when the corresponding queue condition is not satisfied and are signaled or broadcast when another thread changes the queue state.

This prevents customers from adding orders to a full queue and cooks from attempting to retrieve orders from an empty queue.

## Restaurant Lifecycle

The restaurant follows a structured lifecycle:

1. **Open Restaurant:** Allocates the restaurant structure and initializes mutex locks and condition variables.
2. **Create Threads:** Creates customer and cook threads.
3. **Process Orders:** Customers submit orders while cooks retrieve and fulfill them.
4. **Join Threads:** Waits for all customer and cook threads to complete.
5. **Close Restaurant:** Verifies that all received orders have been fulfilled, destroys synchronization resources, and deallocates memory.

## Technologies & Concepts

- C
- Codio
- Linux / Unix environment
- POSIX threads (pthreads)
- Thread synchronization
- Mutex locks
- Condition variables
- Monitor-based synchronization
- Producer-consumer problem
- Bounded-buffer problem
- Shared data structures
- Dynamic memory allocation
- Thread lifecycle management
- Race condition prevention

## Testing & Results

The implementation was tested using the provided reference executable, `BENSCHILLIBOWL_ref`, and the course autograder.

<text weight="semibold" color="success">Autograder Result: 100/100</text>

| Evaluation Category | Result |
|---|---|
| Compilation | Passed |
| Correctness and Synchronization | 50/50 |
| Resource Management and Memory | 30/30 |
| Code Quality and Style | 20/20 |
| Total | 100/100 |

The implementation successfully synchronized customer and cook threads, managed the bounded order queue, handled dynamic memory allocation and deallocation, and ensured that all threads completed before restaurant resources were released.

---

# Key Learning Outcomes

Together, these projects provided practical experience applying operating systems concepts to problems involving concurrent execution and shared resources.

Key concepts explored included:

- Understanding the differences between processes and threads.
- Implementing inter-process communication using shared memory.
- Using System V semaphores to enforce mutual exclusion between processes.
- Creating and managing processes using `fork()`.
- Implementing multithreaded applications using POSIX threads.
- Synchronizing shared resources using mutex locks and condition variables.
- Applying producer-consumer and bounded-buffer synchronization patterns.
- Preventing race conditions through coordinated resource access.
- Managing dynamically allocated memory and synchronization resources.
- Coordinating process and thread termination.

---

**Repository:** Operating Systems – Process & Thread Synchronization  
**Projects:** IPC Using Semaphores; Benschillibowl Restaurant  
**Language:** C  
**Development Environment:** Codio  
**Platform:** Linux / Unix  
**Core Concepts:** Inter-Process Communication, Semaphores, Shared Memory, Pthreads, Mutex Locks, Condition Variables, and Concurrency
