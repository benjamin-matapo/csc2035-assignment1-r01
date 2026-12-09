/*
 * Replace the following string of 0s with your student number
 * 25021836
 */
#include <stdlib.h>
#include <stdbool.h>
#include "pri_jobqueue.h"

static int find_highest(const pri_jobqueue_t* pjq) {
    int best = -1;
    int i;
    for (i = 0; i < pjq->size; i++) {
        unsigned int priority = pjq->jobs[i].priority;
        if (priority < 1)
            continue;
        if (best < 0 || priority < pjq->jobs[best].priority)
            best = i;
    }
    return best;
}

/* 
 * TODO: you must implement this function that allocates a job queue and 
 * initialise it.
 * Hint:
 * - see job_new in job.c
 */
pri_jobqueue_t* pri_jobqueue_new() {
    pri_jobqueue_t* pjq = (pri_jobqueue_t*) malloc(sizeof(pri_jobqueue_t));
    if (!pjq)
        return NULL;
    pri_jobqueue_init(pjq);
    return pjq;
}

/* 
 * TODO: you must implement this function.
 */
void pri_jobqueue_init(pri_jobqueue_t* pjq) {
    int i;
    pjq->buf_size = JOB_BUFFER_SIZE;
    pjq->size = 0;
    for (i = 0; i < JOB_BUFFER_SIZE; i++)
        job_init(&pjq->jobs[i]);
}

/* 
 * TODO: you must implement this function.
 * Hint:
 *      - if a queue is not empty, and the highest priority job is not in the 
 *      last used slot on the queue, dequeueing a job will result in the 
 *      jobs on the queue having to be re-arranged
 *      - remember that the job returned by this function is a copy of the job
 *      that was on the queue
 */
job_t* pri_jobqueue_dequeue(pri_jobqueue_t* pjq, job_t* dst) {
    int best;
    int i;
    job_t* copy;

    if (!pjq || pri_jobqueue_is_empty(pjq))
        return NULL;

    best = find_highest(pjq);
    if (best < 0)
        return NULL;

    copy = job_copy(&pjq->jobs[best], dst);
    if (!copy)
        return NULL;

    for (i = best + 1; i < pjq->size; i++)
        pjq->jobs[i - 1] = pjq->jobs[i];

    pjq->size--;
    job_init(&pjq->jobs[pjq->size]);

    return copy;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - if a queue is not full, and if you decide to store the jobs in 
 *      priority order on the queue, enqueuing a job will result in the jobs 
 *      on the queue having to be re-arranged. However, it is not essential to
 *      store jobs in priority order (it simplifies implementation of dequeue
 *      at the expense of extra work in enqueue). It is your choice how 
 *      you implement dequeue (and enqueue) to ensure that jobs are dequeued
 *      by highest priority job first (see pri_jobqueue.h)
 * - remember that the job passed to this function is copied to the 
 *      queue
 */
void pri_jobqueue_enqueue(pri_jobqueue_t* pjq, job_t* job) {
    if (!pjq || !job || pri_jobqueue_is_full(pjq))
        return;
    if (job->priority < 1)
        return;
    if (!job_copy(job, &pjq->jobs[pjq->size]))
        return;
    pjq->size++;
}
   
/* 
 * TODO: you must implement this function.
 */
bool pri_jobqueue_is_empty(pri_jobqueue_t* pjq) {
    return !pjq || pjq->size <= 0;
}

/* 
 * TODO: you must implement this function.
 */
bool pri_jobqueue_is_full(pri_jobqueue_t* pjq) {
    return !pjq || pjq->size >= pjq->buf_size;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 *      - remember that the job returned by this function is a copy of the 
 *      highest priority job on the queue.
 *      - both pri_jobqueue_peek and pri_jobqueue_dequeue require copying of 
 *      the highest priority job on the queue
 */
job_t* pri_jobqueue_peek(pri_jobqueue_t* pjq, job_t* dst) {
    int best;
    if (!pjq || pri_jobqueue_is_empty(pjq))
        return NULL;
    best = find_highest(pjq);
    if (best < 0)
        return NULL;
    return job_copy(&pjq->jobs[best], dst);
}

/* 
 * TODO: you must implement this function.
 */
int pri_jobqueue_size(pri_jobqueue_t* pjq) {
    return pjq ? pjq->size : 0;
}

/* 
 * TODO: you must implement this function.
 */
int pri_jobqueue_space(pri_jobqueue_t* pjq) {
    if (!pjq || pjq->size >= pjq->buf_size)
        return 0;
    return pjq->buf_size - pjq->size;
}

/* 
 * TODO: you must implement this function.
 *  Hint:
 *      - see pri_jobqeue_new
 */
void pri_jobqueue_delete(pri_jobqueue_t* pjq) {
    free(pjq);
}
