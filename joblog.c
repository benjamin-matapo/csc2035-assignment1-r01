/*
 * Replace the following string of 0s with your student number
 * 250218365
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "joblog.h"

/* 
 * DO NOT EDIT the new_log_name function. It is a private helper 
 * function provided for you to create a log name from a process 
 * descriptor for use when reading, writing and deleting a log file.
 * 
 * You must work out what the function does in order to use it properly
 * and to clean up after use.
 */
static char* new_log_name(proc_t* proc) {
    static char* joblog_name_fmt = "%s/%.31s%07d.txt";
                                // string format for the name of a log file
                                // declared static to have only one instance

    if (!proc)
        return NULL;

    char* log_name;
            
    asprintf(&log_name, joblog_name_fmt, JOBLOG_PATH, proc->type_label,
        proc->id);

    return log_name;
}

/* 
 * DO NOT EDIT the joblog_init function that sets up the log directory 
 * if it does not already exist.
 */
int joblog_init(proc_t* proc) {
    if (!proc) {
        errno = EINVAL;
        return -1;
    }
        
    int r = 0;
    if (proc->is_init) {
        struct stat sb;
    
        if (stat(JOBLOG_PATH, &sb) != 0) {
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }  else if (!S_ISDIR(sb.st_mode)) {
            unlink(JOBLOG_PATH);
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }
    }

    joblog_delete(proc);    // in case log exists for proc
    
    return r;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - you have to go to the beginning of the line represented
 *      by entry_num to read the required entry
 * - see job.h for a function to create a job from its string representation
 */
job_t* joblog_read(proc_t* proc, int entry_num, job_t* job) {
    int saved = errno;
    char* log_name;
    FILE* fp;
    char buf[JOB_STR_SIZE];
    size_t n;
    int nl;
    job_t* result;

    if (!proc || entry_num < 0) {
        errno = saved;
        return NULL;
    }

    log_name = new_log_name(proc);
    if (!log_name) {
        errno = saved;
        return NULL;
    }

    fp = fopen(log_name, "r");
    free(log_name);
    if (!fp) {
        errno = saved;
        return NULL;
    }

    if (fseek(fp, (long) entry_num * JOB_STR_SIZE, SEEK_SET) != 0) {
        fclose(fp);
        errno = saved;
        return NULL;
    }

    n = fread(buf, 1, JOB_STR_SIZE - 1, fp);
    nl = fgetc(fp);
    fclose(fp);

    if (n != JOB_STR_SIZE - 1 || nl != '\n') {
        errno = saved;
        return NULL;
    }

    buf[JOB_STR_SIZE - 1] = '\0';
    result = str_to_job(buf, job);
    errno = saved;
    return result;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - remember new entries are appended to a log file
 * - see the hint for joblog_read
 */
void joblog_write(proc_t* proc, job_t* job) {
    int saved = errno;
    char* log_name;
    char line[JOB_STR_SIZE];
    FILE* fp;

    if (!proc || !job) {
        errno = saved;
        return;
    }

    log_name = new_log_name(proc);
    if (!log_name) {
        errno = saved;
        return;
    }

    if (!job_to_str(job, line)) {
        free(log_name);
        errno = saved;
        return;
    }

    fp = fopen(log_name, "a");
    free(log_name);
    if (!fp) {
        errno = saved;
        return;
    }

    if (fprintf(fp, "%s\n", line) != JOB_STR_SIZE) {
        fclose(fp);
        errno = saved;
        return;
    }

    if (fclose(fp) != 0) {
        errno = saved;
        return;
    }

    errno = saved;
}

/* 
 * TODO: you must implement this function.
 */
void joblog_delete(proc_t* proc) {
    int saved = errno;
    char* log_name;

    if (!proc) {
        errno = saved;
        return;
    }

    log_name = new_log_name(proc);
    if (log_name) {
        unlink(log_name);
        free(log_name);
    }

    errno = saved;
}