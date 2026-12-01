
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int data = 0;
int read_count = 0;
int waiting_writers = 0;
int writing = 0;

sem_t roomEmpty;
pthread_mutex_t mutex;
pthread_cond_t cond;

// Reader function
void* reader(void* arg)
{
    int id = *(int*)arg;

    pthread_mutex_lock(&mutex);

    while(writing || waiting_writers > 0)
        pthread_cond_wait(&cond, &mutex);

    read_count++;

    pthread_mutex_unlock(&mutex);

    printf("Reader %d reading data = %d\n", id, data);
    sleep(1);

    pthread_mutex_lock(&mutex);

    read_count--;

    if(read_count == 0)
        pthread_cond_broadcast(&cond);

    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Writer function
void* writer(void* arg)
{
    int id = *(int*)arg;

    sem_wait(&roomEmpty);

    pthread_mutex_lock(&mutex);

    waiting_writers++;

    while(writing || read_count > 0)
        pthread_cond_wait(&cond, &mutex);

    waiting_writers--;
    writing = 1;

    pthread_mutex_unlock(&mutex);

    data++;

    printf("Writer %d writing data = %d\n", id, data);
    sleep(1);

    pthread_mutex_lock(&mutex);

    writing = 0;

    pthread_cond_broadcast(&cond);

    pthread_mutex_unlock(&mutex);

    sem_post(&roomEmpty);

    return NULL;
}

int main()
{
    pthread_t r[5], w[3];
    int rid[5], wid[3];

    sem_init(&roomEmpty, 0, 1);
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create 5 reader threads
    for(int i = 0; i < 5; i++)
    {
        rid[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &rid[i]);
    }

    // Create 3 writer threads
    for(int i = 0; i < 3; i++)
    {
        wid[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &wid[i]);
    }

    // Wait for readers
    for(int i = 0; i < 5; i++)
        pthread_join(r[i], NULL);

    // Wait for writers
    for(int i = 0; i < 3; i++)
        pthread_join(w[i], NULL);

    sem_destroy(&roomEmpty);
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    printf("\nAll threads completed.\n");

    return 0;
}



/*
================================================================================
1. THEORY: Readers-Writers Problem (Writer Priority) using Mutex, Cond & Semaphore
================================================================================
- The Readers-Writers problem is a classic synchronization problem where
  multiple threads access a shared resource (`data`):
  * Multiple Readers can read simultaneously without conflict.
  * Writers require exclusive access (no other reader or writer can access
    `data` while a writer is writing).
- This implementation gives priority to Writers (`waiting_writers > 0` blocks
  new readers) to prevent writer starvation:
  * `pthread_mutex_t mutex`: Protects shared state (`read_count`, `writing`,
    `waiting_writers`).
  * `pthread_cond_t cond`: Allows threads to wait/signal when conditions
    change (`pthread_cond_wait` / `pthread_cond_broadcast`).
  * `sem_t roomEmpty`: Ensures only one writer enters the writing section at
    a time.

================================================================================
2. PSEUDO-CODE
================================================================================
Reader:
1. Lock mutex.
2. While (writing == 1 OR waiting_writers > 0): wait on cond.
3. Increment read_count; Unlock mutex.
4. Read shared data.
5. Lock mutex; Decrement read_count.
6. If read_count == 0: broadcast cond.
7. Unlock mutex.

Writer:
1. sem_wait(roomEmpty).
2. Lock mutex; Increment waiting_writers.
3. While (writing == 1 OR read_count > 0): wait on cond.
4. Decrement waiting_writers; Set writing = 1; Unlock mutex.
5. Modify shared data.
6. Lock mutex; Set writing = 0; broadcast cond; Unlock mutex.
7. sem_post(roomEmpty).

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What is the difference between a Mutex and a Semaphore?
    -> A Mutex is a locking mechanism with ownership (only the thread that
       locks it can unlock it). A Semaphore is a signaling mechanism (any
       thread can call `sem_post`).
Q2. Why do we use a `while` loop instead of an `if` statement with
    `pthread_cond_wait`?
    -> To guard against spurious wakeups and re-check the condition after
       re-acquiring the mutex.
Q3. What is a Race Condition, and how does this code prevent it?
    -> A race condition occurs when multiple threads access/modify shared data
       concurrently without synchronization. Here, `mutex`, `cond`, and
       `roomEmpty` serialize access to shared variables and `data`.
Q4. Why is `waiting_writers > 0` checked in the Reader?
    -> To give priority to waiting writers so they do not starve if readers
       keep arriving continuously.
================================================================================
*/
