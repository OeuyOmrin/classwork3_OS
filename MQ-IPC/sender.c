#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <string.h>
#include "common.h"

int main() {
    mqd_t mq;
    struct mq_attr attr;

    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = 256;
    attr.mq_curmsgs = 0;

    mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0666, &attr);
    if(mq == -1) {
        perror("mq_open failed");
        exit(1);
    }

    char *message = "Hello from Sender!";
    mq_send(mq, message, strlen(message)+1, 0);
    printf("Sender sent: %s\n", message);

    mq_close(mq);
    return 0;
}
