#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include "chat.h"

static void die(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

int main()
{
    key_t key = ftok("chat.h", 65);
    if (key == -1)
        die("ftok");

    int qid = msgget(key, 0666 | IPC_CREAT);
    if (qid == -1)
        die("msgget");

    printf("Process B started. Type messages and press Enter.\n");

    ChatMsg msg;
    ssize_t n;

    while (1)
    {
        // Receive from A
        if ((n = msgrcv(qid, &msg, sizeof(msg.text), 1, 0)) == -1)
            die("msgrcv");

        printf("Friend: %s\n", msg.text);

        // Send reply
        printf("You: ");
        fflush(stdout);
        if (!fgets(msg.text, MAX_TEXT, stdin))
            break;
        msg.text[strcspn(msg.text, "\n")] = '\0';
        msg.mtype = 2;

        if (msgsnd(qid, &msg, sizeof(msg.text), 0) == -1)
            die("msgsnd");
    }

    return 0;
}
