#include<stdio.h>
#include<stdlib.h>

#include "s2html_event.h"
#include "s2html_conv.h"

int main(int argc,char *argv[])
{
    if(argc < 3)
    {
        printf("Usage: ./s2html <source_file.c> <output_file.html>\n");
        exit(0);
    }

    FILE *src_fp = fopen(argv[1], "r");
    FILE *dest_fp = fopen(argv[2], "w");

    if(src_fp == NULL || dest_fp == NULL)
    {
        printf("Error: Either file pointer is NULL.\n");
        exit(0);
    }

    State_t state = STATE_IDLE;
    Event_t event;

    // Buffer to store temporary code tokens
    char buffer[200];

    html_start(dest_fp);

    //Loop utill EVENT_EOF is reached
    while ((event = read_event(src_fp, buffer, &state)) != EVENT_EOF)
    {
        write_token_to_html(dest_fp, event, buffer);
    }

    html_end(dest_fp);

    fclose(src_fp);
    fclose(dest_fp);

    printf("Conversion completed successfully!!\n");

    return 0;
}   