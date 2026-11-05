// Amaia Murat 004002220

#include  <stdio.h>
#include  <stdlib.h>
#include  <sys/types.h>
#include  <sys/ipc.h>
#include  <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h> // Added for rand() number generation
#include <signal.h>
#include <errno.h>

void  ClientProcess(int [], int);

volatile sig_atomic_t stop = 0;

// Initialize semaphore

union semun{
  int val;
  struct semid_ds *buf;
  unsigned short *array;
};

// Signal handler for the parent process termination

void handle_signal(int sig){
  (void)sig;
  stop = 1;
}

// Lock the semaphore before accessing shared memory

void SemaphoreWait(int semaphore_id){
  struct sembuf operation;
  
  operation.sem_num = 0;
  operation.sem_op = -1;
  operation.sem_flg = 0;

  // Wait until the semaphore can be acquired

  while (semop(semaphore_id, &operation, 1) == -1){
    if (errno != EINTR){

      perror("*** semop wait error ***");
      exit(1);

    }
  }
}

// Unlock the semaphore after accessing shared mem

void SemaphoreSignal(int semaphore_id){

  struct sembuf operation;

  operation.sem_num = 0;
  operation.sem_op = 1;
  operation.sem_flg = 0;

  // Release the semaphore so the other process can access the shared mem 
  if (semop(semaphore_id, &operation, 1) == -1){
    
    perror("*** semop signal error ***");
    exit(1);

  }
}

int  main(int  argc, char *argv[])

{

     int ShmID;
     int *ShmPTR;
     int semaphore_id;
     pid_t pid;
     int status;

     // No command line arguments are needed
     if (argc != 1) {

          printf("Use: %s\n", argv[0]);
          exit(1);

     }

     // Shared memory modified to store one integer for the Bank Account
     ShmID = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
     if (ShmID < 0) {

          printf("*** shmget error (server) ***\n");
          exit(1);

     }
     printf("Process has received a shared memory of one integers...\n");

     ShmPTR = (int *) shmat(ShmID, NULL, 0);
     
     // Checks whether shmat() failed
     if (ShmPTR == (int  *) -1) {

          printf("*** shmat error (server) ***\n");
          shmctl(ShmID, IPC_RMID, NULL);
          exit(1);

     }
     
     printf("Process has attached the shared memory...\n");


    // Create a semaphore to protect the shared Bank Account
    
    semaphore_id = semget(IPC_PRIVATE, 1, IPC_CREAT | 0666);
    if (semaphore_id < 0){

      printf(" *** semget error (server) ***\n");
      shmdt((void *) ShmPTR);
      shmctl(ShmID, IPC_RMID, NULL);
      exit(1);

    }

    // Initialize the semaphore to 1 so a process can acquire it
    
    union semun semaphore_settings;
    semaphore_settings.val = 1;

    if (semctl(semaphore_id, 0, SETVAL, semaphore_settings) == -1){

      printf("*** semctl error (server) ***\n");
      shmdt((void *) ShmPTR);
      shmctl(ShmID, IPC_RMID, NULL);
      semctl(semaphore_id, 0, IPC_RMID);
      exit(1);

    }

    printf("Process has created an initialized a semaphore...\n");



     // 0 = Dear old Dad's turn, 1 = Poor Student's turn
    
     ShmPTR[0] = 0; // Initialize Bank Account to 0

     printf("Orig Bank Account = %d\n", ShmPTR[0]);
     srand(time(NULL) + getpid()); // Added seed random number generator

     fflush(stdout);
     pid = fork();

     if (pid < 0) {

          printf("*** fork error (server) ***\n");
          shmdt((void *) ShmPTR);
          shmctl(ShmID, IPC_RMID, NULL);
          semctl(semaphore_id, 0, IPC_RMID);
          exit(1);

     }

     // Poor Student Process

     else if (pid == 0) {
          ClientProcess(ShmPTR, semaphore_id);
          exit(0);
     }

     // Dear old Dad Parent Process

     else {

      int balance = 0;
      int amount;
      int decision;

      // Arrange signal handling for the parent process
      
      signal(SIGTERM, handle_signal);
      signal(SIGINT, handle_signal);

      // Parent loops until it gets a terminal signal

      while (!stop){
        
        // Sleep between 0 and 5 seconds before checking the balance

        sleep(rand() % 6);

        if (stop){
          break;
        }

        // Dad checks the account bal

        printf("Dear Old Dad: Attempting to Check Balance\n");

        // Randomly decide if Dad will deposit or check the account bal

        decision = rand() % 2;
        if (decision % 2 == 0){

            // Acquire the semaphore before accessing shared mem

            SemaphoreWait(semaphore_id);

            // Copy bank account into local variable

            balance = ShmPTR[0];

            // If his last bal is < 100, Dad tries to deposit
            
            if (balance < 100) {


              // Randomly generate deposit amount 0 < x < 100 inclusive

              amount = rand() % 101;

              if (rand() % 2 == 0){
              
                // Add the deposit to the current balance

                balance += amount;
                printf("Dear old Dad: Deposits $%d / Balance = $%d\n", amount, balance);

              }
              else {
              
                // Dad doesn't have money to give

                printf("Dear old Dad: Doesn't have any money to give\n");

              }

              ShmPTR[0] = balance;
            
          }

          else {
            printf("Dear old Dad: Thinks Student has enough Cash ($%d)\n", balance);
          }

          // Release semaphore after accessing shared memory

          SemaphoreSignal(semaphore_id);

      }

      else {
        printf("Dear old Dad: Last Checking Balance = $%d\n", balance);

      }

    }

    // Terminate the child process when Dad recieves a termination signal

    kill(pid, SIGTERM);

    // Wait for the child process to finish 

    if (wait(&status) == -1 && errno != ECHILD) {
      printf("*** wait error (server) ***\n");

    }
    
    printf("Process has detected the completion of its child...\n");

    // Detach shared memory 

    if (shmdt((void *) ShmPTR) == -1) {
      
      printf("*** shmdt error (server) ***\n");
      exit(1);

    }

    printf("Process has detached its shared memory...\n");
    shmctl(ShmID, IPC_RMID, NULL);
    printf("Process has removed its shared memory...\n");

    // Remove semaphore

    semctl(semaphore_id, 0, IPC_RMID);
    printf("Process has removed its semaphore...\n");
    printf("Process exits...\n");

  }
  return 0;
}

void  ClientProcess(int  SharedMem[], int semaphore_id)
{

  int balance = 0;
  int need;
  int decision;

  srand(time(NULL) + getpid()); // Added seed random number generator for the child

  // Child loops until termination
  while (1) {

    sleep(rand() % 6);
    printf("Poor Student: Attempting to Check Balance\n");

    // Randomly decide if the student will withdraw or check bal

    decision = rand() % 2;

    if (decision % 2 == 0){

      // Acquire the semaphore before accessing shared memory

      SemaphoreWait(semaphore_id);

      // Copy bank account into local var

      balance = SharedMem[0];

      // Generate the amount of money Student needs 0 < x < 50 inclusive

      need = rand() % 51;
      printf("Poor Student needs $%d\n", need);

      // Withdraw if there is enough money
      
      if (need <= balance){

        balance -= need;
        printf("Poor Student: Withdraws $%d / Balance = $%d\n", need, balance);
      
      }
      
      else {

      printf("Poor Student: Not Enough Cash ($%d)\n", balance); // Not enough cash

    }

    SharedMem[0] = balance; // Copy local account to Bank Account

    // Release the semaphore

    SemaphoreSignal(semaphore_id);

  }

  else {
    printf("Poor Student: Last Checking Balance = $%d\n", balance);
  }
}
}