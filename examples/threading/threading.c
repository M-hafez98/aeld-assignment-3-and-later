#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Optional: use these functions to add debug or error prints to your application
#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

static int msleep_milliseconds(int milliseconds)
{
    struct timespec remaining;
    struct timespec request;

    if (milliseconds < 0)
        return -1;

    request.tv_sec = milliseconds / 1000;
    request.tv_nsec = (milliseconds % 1000) * 1000000L;

    while (nanosleep(&request, &remaining) == -1) {
        if (errno != EINTR)
            return -1;
        request = remaining;
    }

    return 0;
}

void* threadfunc(void* thread_param)
{

    // TODO: wait, obtain mutex, wait, release mutex as described by thread_data structure
    // hint: use a cast like the one below to obtain thread arguments from your parameter
    struct thread_data* thread_func_args = (struct thread_data *) thread_param;
    msleep_milliseconds(thread_func_args->wait_to_obtain_ms);
    int r = pthread_mutex_lock(thread_func_args->mutex);
    if (r != 0)
    {
        thread_func_args->thread_complete_success = false;
        return thread_param;
    }
    msleep_milliseconds(thread_func_args->wait_to_release_ms);
    r = pthread_mutex_unlock(thread_func_args->mutex);
    if (r != 0)
    {
        thread_func_args->thread_complete_success = false;
        return thread_param;
    }
    thread_func_args->thread_complete_success = true;

    return thread_param;
}


bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex,int wait_to_obtain_ms, int wait_to_release_ms)
{
    /**
     * TODO: allocate memory for thread_data, setup mutex and wait arguments, pass thread_data to created thread
     * using threadfunc() as entry point.
     *
     * return true if successful.
     *
     * See implementation details in threading.h file comment block
     */
    struct thread_data *thread_data_ptr = (struct thread_data *) malloc(sizeof(struct thread_data));
    if(thread_data_ptr == NULL)
    {
        return false;
    }
    thread_data_ptr->wait_to_obtain_ms = wait_to_obtain_ms;
    thread_data_ptr->wait_to_release_ms = wait_to_release_ms;
    thread_data_ptr->mutex = mutex;
    int ret = pthread_create(thread, NULL, threadfunc, (void *)thread_data_ptr);
    if(ret != 0)
    {
        free(thread_data_ptr);
        return false;
    }

    return true;
}

