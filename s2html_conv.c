#include <stdio.h>
#include <string.h>

#include "s2html_conv.h"

// Writes HTML initial tags
void html_start(FILE *dest_fp)
{
    if(dest_fp == NULL)
    {
        printf("Error in opening the file.\n");
        return;
    }

    // Write opening tags; links to styles.css
    fprintf(dest_fp, "<!DOCTYPE html>\n");
    fprintf(dest_fp, "<html>\n");
    fprintf(dest_fp, "<head>\n");
    fprintf(dest_fp, "<title>HTML Source Code Generator</title>\n");
    fprintf(dest_fp, "<link rel=\"stylesheet\" type=\"text/css\" href=\"styles.css\">\n");
    fprintf(dest_fp, "</head>\n");
    fprintf(dest_fp, "<body>\n");
    fprintf(dest_fp, "<pre>\n");
}

// Writes HTML closing tags
void html_end(FILE *dest_fp)
{
    if(dest_fp == NULL)
    {
        printf("Error: Destination file pointer is NULL.\n");
        return;
    }

    fprintf(dest_fp, "</pre>\n");
    fprintf(dest_fp, "</body>\n");
    fprintf(dest_fp, "</html>\n");
}

// Converts unsafe HTML entities (<, >, &) to safe entity strings
void write_html_escaped(FILE *dest_fp, const char *str)
{
    if(dest_fp == NULL || str == NULL)
    {
        return;
    }
    int i = 0;
    while(str[i] != '\0')
    {
        if(str[i] == '<')
        {
            fprintf(dest_fp, "&lt;");
        }
        else if(str[i] == '>')
        {
            fprintf(dest_fp,"&gt;");
        }
        else if(str[i] == '&')
        {
            fprintf(dest_fp, "&amp;");
        }
        else
        {
            fputc(str[i], dest_fp);
        }
        i++;
    }

}

// Writes formatted token wrapped in class-styled span tags
void write_token_to_html(FILE *dest_fp, Event_t event, const char *buffer)
{
    if(dest_fp == NULL || buffer == NULL)
    {
        return;
    }

    switch(event)
    {   
        case EVENT_KEYWORD:
            fprintf(dest_fp, "<span class=\"keyword\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_PREPROCESSOR:
            fprintf(dest_fp, "<span class=\"preprocessor\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_HEADER_FILE:
            fprintf(dest_fp, "<span class=\"header_file\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_STRING:
            fprintf(dest_fp, "<span class=\"string\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_COMMENT:
            fprintf(dest_fp, "<span class=\"comment\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_NUMERIC_CONSTANT:
            fprintf(dest_fp, "<span class=\"numeric_constant\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_ASCII_CHAR:
            fprintf(dest_fp, "<span class=\"ascii_char\">");
            write_html_escaped(dest_fp, buffer);
            fprintf(dest_fp, "</span>");
            break;

        case EVENT_REGULAR_EXP:
        case EVENT_NONE:
        default:
            write_html_escaped(dest_fp, buffer);
            break;
    }
}
