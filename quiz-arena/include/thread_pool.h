#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

/* ============================================================
   STRUCTURES DU THREAD POOL
   ============================================================ */

/**
 * Tâche à exécuter par un worker
 */
typedef struct tp_task {
    void (*function)(void *);   /* Fonction à appeler */
    void *arg;                   /* Argument de la fonction */
    struct tp_task *next;        /* Tâche suivante */
} tp_task_t;

/**
 * File de tâches (Producteur/Consommateur)
 */
typedef struct {
    tp_task_t *head;             /* Début de la file */
    tp_task_t *tail;             /* Fin de la file */
    pthread_mutex_t mutex;       /* Protection de la file */
    pthread_cond_t cond;         /* Attente de nouvelles tâches */
    int shutdown;                /* 1 = arrêt demandé */
} tp_task_queue_t;

/**
 * Thread Pool
 */
typedef struct thread_pool {
    pthread_t *threads;          /* Tableau des threads workers */
    int thread_count;            /* Nombre de workers */
    tp_task_queue_t queue;       /* File de tâches partagée */
} thread_pool_t;

/* ============================================================
   FONCTIONS DU THREAD POOL
   ============================================================ */

/**
 * Crée un thread pool avec num_threads workers
 * Retourne le pool initialisé, ou NULL si erreur
 */
thread_pool_t *thread_pool_create(int num_threads);

/**
 * Soumet une tâche au pool
 * Retourne 0 si OK, -1 si erreur
 */
int thread_pool_submit(thread_pool_t *pool, void (*func)(void *), void *arg);

/**
 * Arrête proprement le thread pool
 * Attend que tous les workers terminent
 */
void thread_pool_shutdown(thread_pool_t *pool);

/**
 * Détruit le thread pool et libère la mémoire
 */
void thread_pool_destroy(thread_pool_t *pool);

/**
 * Retourne le nombre de tâches en attente
 */
int thread_pool_pending_tasks(thread_pool_t *pool);

#endif /* THREAD_POOL_H */