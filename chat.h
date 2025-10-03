// chat.h
#ifndef CHAT_H
#define CHAT_H

#define MAX_TEXT 128

typedef struct
{
    long mtype;          // Message type (> 0)
    char text[MAX_TEXT]; // Message text
} ChatMsg;

#endif
