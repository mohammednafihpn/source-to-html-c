#ifndef S2HTML_EVENT_H
#define S2HTML_EVENT_H

#include<stdio.h> 

/*
 * State_t Enumeration
 * Defines all parser engine state machine states.
 */
typedef enum
{
    STATE_IDLE,
    STATE_KEYWORD,
    STATE_PREPROCESSOR,
    STATE_HEADER_FILE,
    STATE_STRING,
    STATE_SINGLE_LINE_COMMENT,
    STATE_MULTI_LINE_COMMENT,
    STATE_NUMERIC_CONSTANT,
    STATE_ASCII_CHAR
}State_t;

/*
 * Event_t Enumeration
 * Defines token types returned when a state transition ends.
 */
typedef enum
{
    EVENT_NONE,
    EVENT_KEYWORD,
    EVENT_PREPROCESSOR,
    EVENT_HEADER_FILE,
    EVENT_STRING,
    EVENT_COMMENT,
    EVENT_NUMERIC_CONSTANT,
    EVENT_ASCII_CHAR,
    EVENT_REGULAR_EXP,
    EVENT_EOF
}Event_t;

/* State machine engine prototype */
Event_t read_event(FILE *fp, char *buffer, State_t *state);

/* Helper function prototype */
int is_keyword(const char *buffer);


#endif