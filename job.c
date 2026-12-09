/*
 * Replace the following string of 0s with your student number
 * 250218365
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "job.h"

static int label_is_valid(const char* label) {
    return label && strnlen(label, MAX_NAME_SIZE) == MAX_NAME_SIZE - 1;
}

static void set_padded_label(char dst[MAX_NAME_SIZE], const char* label) {
    size_t i = 0;
    if (label) {
        while (i < MAX_NAME_SIZE - 1 && label[i] != '\0') {
            dst[i] = label[i];
            i++;
        }
    }
    while (i < MAX_NAME_SIZE - 1) {
        dst[i++] = '*';
    }
    dst[MAX_NAME_SIZE - 1] = '\0';
}

/* 
 * DO NOT EDIT the job_new function.
 */
job_t* job_new(pid_t pid, unsigned int id, unsigned int priority, 
    const char* label) {
    return job_set((job_t*) malloc(sizeof(job_t)), pid, id, priority, label);
}

/* 
 * TODO: you must implement this function
 */
job_t* job_copy(job_t* src, job_t* dst) {
    if (!src || !label_is_valid(src->label))
        return NULL;
    if (src == dst)
        return src;
    if (!dst) {
        dst = (job_t*) malloc(sizeof(job_t));
        if (!dst)
            return NULL;
    }
    *dst = *src;
    return dst;
}

/* 
 * TODO: you must implement this function
 */
void job_init(job_t* job) {
    if (!job)
        return;
    job->pid = 0;
    job->id = 0;
    job->priority = 0;
    memcpy(job->label, PAD_STRING, MAX_NAME_SIZE);
}

/* 
 * TODO: you must implement this function
 */
bool job_is_equal(job_t* j1, job_t* j2) {
    if (j1 == j2)
        return true;
    if (!j1 || !j2)
        return false;
    return j1->pid == j2->pid
        && j1->id == j2->id
        && j1->priority == j2->priority
        && strcmp(j1->label, j2->label) == 0;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - read the information in job.h about padding and truncation of job
 *      labels
 */
job_t* job_set(job_t* job, pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {
    if (!job)
        return NULL;
    job->pid = pid;
    job->id = id;
    job->priority = priority;
    set_padded_label(job->label, label);
    return job;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see malloc and calloc system library functions for dynamic allocation, 
 *      and the documentation in job.h for when to do dynamic allocation
 */
char* job_to_str(job_t* job, char* str) {
    int allocated = 0;
    int n;

    if (!job || !label_is_valid(job->label))
        return NULL;

    if (!str) {
        str = (char*) malloc(JOB_STR_SIZE);
        if (!str)
            return NULL;
        allocated = 1;
    }

    n = snprintf(str, JOB_STR_SIZE, JOB_STR_FMT, (int) job->pid, job->id,
        job->priority, job->label);
    if (n != JOB_STR_SIZE - 1) {
        if (allocated)
            free(str);
        return NULL;
    }

    return str;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see the hint for job_to_str
 */
job_t* str_to_job(char* str, job_t* job) {
    int pid;
    unsigned int id;
    unsigned int priority;
    char label[MAX_NAME_SIZE];
    char check[JOB_STR_SIZE];

    if (!str || strlen(str) != JOB_STR_SIZE - 1)
        return NULL;

    if (sscanf(str, JOB_STR_FMT, &pid, &id, &priority, label) != 4)
        return NULL;

    if (!label_is_valid(label))
        return NULL;

    if (snprintf(check, JOB_STR_SIZE, JOB_STR_FMT, pid, id, priority, label)
            != JOB_STR_SIZE - 1 || strcmp(check, str) != 0)
        return NULL;

    if (!job) {
        job = (job_t*) malloc(sizeof(job_t));
        if (!job)
            return NULL;
    }

    job->pid = (pid_t) pid;
    job->id = id;
    job->priority = priority;
    memcpy(job->label, label, MAX_NAME_SIZE);

    return job;
}

/* 
 * TODO: you must implement this function
 * Hint:
 * - look at the allocation of a job in job_new
 */
void job_delete(job_t* job) {
    free(job);
}