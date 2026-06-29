#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define union semun as required by semctl
union semun {
    int val;                // Value for SETVAL
    struct semid_ds *buf;   // Buffer for IPC_STAT, IPC_SET
    unsigned short *array;  // Array for GETALL, SETALL
    struct seminfo *__buf;  // Buffer for IPC_INFO (Linux-specific)
};

shmget(int key, size_t size, int shmflg) {
    // Create a shared memory segment
    int shmid = shmget(key, size, shmflg);
    if (shmid < 0) {
        return -1; // Error creating shared memory segment
    }
    return shmid;
}
shmctl(int shmid, int cmd, struct shmid_ds *buf) {
    // Control operations on a shared memory segment
    int result = shmctl(shmid, cmd, buf);
    if (result < 0) {
        return -1; // Error controlling shared memory segment
    }
    return 0;
}
shmat(int shmid, const void *shmaddr, int shmflg) {
    // Attach a shared memory segment
    void *shmaddr = shmat(shmid, shmaddr, shmflg);
    if (shmaddr == (void *)-1) {
        return NULL; // Error attaching shared memory segment
    }
    return shmaddr;
}
shmdt(const void *shmaddr) {
    // Detach a shared memory segment
    int result = shmdt(shmaddr);
    if (result < 0) {
        return -1; // Error detaching shared memory segment
    }
    return 0;
}
semget(int key, int nsems, int semflg) {
    // Create a semaphore set
    int semid = semget(key, nsems, semflg);
    if (semid < 0) {
        return -1; // Error creating semaphore set
    }
    return semid;
}
semctl(int semid, int semnum, int cmd, union semun arg) {
    // Control operations on a semaphore
    int result = semctl(semid, semnum, cmd, arg);
    if (result < 0) {
        return -1; // Error controlling semaphore
    }
    return 0;
}
semop(int semid, struct sembuf *sops, size_t nsops) {
    // Perform operations on a semaphore
    int result = semop(semid, sops, nsops);
    if (result < 0) {
        return -1; // Error performing semaphore operation
    }
    return 0;
}
// Example usag