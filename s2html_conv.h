#ifndef S2HTML_CONV_H
#define S2HTML_CONV_H


#include<stdio.h>
#include "s2html_event.h"

//HTML Generator Interface Prototype


// HTML document opening generator
void html_start(FILE *dest_fp);

// HTML document closing generator
void html_end(FILE *dest_fp);

// Formats token into CSS <span> element
void write_token_to_html(FILE *dest_fp, Event_t event, const char *buffer);

// Escapes special characters like '<', '>', and '&' to HTML entities
void write_html_escaped(FILE *dest_fp, const char *str);



#endif