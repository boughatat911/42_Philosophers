#include <pthread.h>
#include <stdio.h>

int counter = 0;
pthread_mutex_t lock;

void* increment(void* arg) {
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock);   // khdem lock
        counter++;                   // zid 1 f counter
        pthread_mutex_unlock(&lock); // khdem unlock
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    // pthread_mutex_init(&lock, NULL); // bda l mutex

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, increment, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // pthread_mutex_destroy(&lock); // 7yd l mutex

    printf("Counter = %d\n", counter);
    return 0;
}
