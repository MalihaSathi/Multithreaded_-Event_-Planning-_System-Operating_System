#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
int planners = 5;
int max_events = 3;

sem_t planner_sem;
sem_t collab_sem;

pthread_mutex_t spot;
pthread_mutex_t decor;
pthread_mutex_t av;

void* planner(void* arg)
{
    int id = *(int*)arg;

    sem_wait(&planner_sem);

    printf("\nPlanner %d started planning event\n", id);

    sem_wait(&collab_sem);
    printf("Planner %d discussing wedding ideas\n", id);
    sleep(2);
    sem_post(&collab_sem);

    pthread_mutex_lock(&spot);
    printf("Planner %d using wedding spot\n", id);
    sleep(2);
    pthread_mutex_unlock(&spot);

   
    pthread_mutex_lock(&decor);
    printf("Planner %d doing decoration\n", id);
    sleep(2);
    pthread_mutex_unlock(&decor);

    pthread_mutex_lock(&av);
    printf("Planner %d setting music system\n", id);
    sleep(2);
    pthread_mutex_unlock(&av);

    printf("Planner %d finished event\n", id);

    sem_post(&planner_sem);

    return NULL;
}

int main()
{

    printf("\n\t\tTed’s Stories Event Planning System\n");
    printf("\nTotal Event Planner :%d\n",planners);
    printf("\nMaximum number of planners work at the same time :%d\n",max_events);
    pthread_t t[5];
    int id[5];

    sem_init(&planner_sem, 0, max_events);
    sem_init(&collab_sem, 0, 2);

    pthread_mutex_init(&spot, NULL);
    pthread_mutex_init(&decor, NULL);
    pthread_mutex_init(&av, NULL);

    for(int i=0;i<planners;i++)
    {
        id[i]=i+1;
        pthread_create(&t[i], NULL, planner, &id[i]);
    }

    for(int i=0;i<planners;i++)
    {
        pthread_join(t[i], NULL);  
    }

    sem_destroy(&planner_sem);
    sem_destroy(&collab_sem);

    pthread_mutex_destroy(&spot);
    pthread_mutex_destroy(&decor);
    pthread_mutex_destroy(&av);
    
    printf("All work done\n");

    return 0;
}

  
