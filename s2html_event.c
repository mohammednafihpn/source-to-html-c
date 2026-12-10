#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "s2html_event.h"

//Array of standard C keyword
static const char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "int", "long", "register", "restrict", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};

// Returns 1 if string is a C keyword, 0 otherwise
int is_keyword(const char *buffer)
{
    if(buffer == NULL)
    {
        return 0;
    }
    int num_keywords = sizeof(keywords)/sizeof(keywords[0]);
    for(int i = 0; i < num_keywords; i++)
    {
        if(strcmp(buffer,keywords[i])  == 0)
        {
            return 1; // It is a C keyword
        }
    }
    return 0; // Not a keyword (regular identifier)
}

// Core parser event reader
Event_t read_event(FILE *fp, char *buffer, State_t *state)
{
    if(fp == NULL || buffer == NULL || state == NULL)
    {
        return EVENT_NONE;
    }

    int ch,next_ch;
    int i = 0;
    
    switch(*state)
    {
        case STATE_IDLE:
            ch = fgetc(fp);
            if(ch == EOF)
            {
                return EVENT_EOF;
            }

            // 1. Keyword / Identifier
            if(isalpha(ch) || ch == '_')
            {
                *state = STATE_KEYWORD;
                buffer[i++] = ch;

                //keep reading rest of the word
                while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '_'))
                {
                    buffer[i++] = ch;
                }

                // Put back the delimiter character (space, operator, newline, etc.)
                if (ch != EOF)
                {
                    ungetc(ch,fp);
                }

                buffer[i] = '\0';
                *state = STATE_IDLE;  // Reset state back to IDLE

                // Check if the buffered word is a C keyword
                return is_keyword(buffer) ? EVENT_KEYWORD : EVENT_NONE;
            }
            // 2. Numeric Constant
            else if(isdigit(ch))
            {
                *state = STATE_NUMERIC_CONSTANT;
                buffer[i++] = ch;

                while ((ch = fgetc(fp)) != EOF && (isalnum(ch) || ch == '.'))
                {
                    buffer[i++] = ch;
                }

                if (ch != EOF)
                {
                    ungetc(ch,fp);
                }

                buffer[i] = '\0';
                *state = STATE_IDLE;
                return EVENT_NUMERIC_CONSTANT;
            }
            // 3. Preprocessor Directive
            else if(ch == '#')
            {
                *state = STATE_PREPROCESSOR;
                buffer[i++] = ch;

                while ((ch = fgetc(fp)) != EOF && ch != '\n')
                {
                    buffer[i++] = ch;
                }

                if (ch != EOF)
                {
                    ungetc(ch,fp);
                }

                buffer[i] = '\0';
                *state = STATE_IDLE;
                return EVENT_PREPROCESSOR;
            }
            // 4. String Literal
            else if(ch == '"')
            {
                *state = STATE_STRING;
                buffer[i++] = ch;

                while ((ch = fgetc(fp)) != EOF)
                {
                    buffer[i++] = ch;
                    if(ch == '"' && buffer[i - 2] != '\\')
                    {
                        break;
                    }
                }
                buffer[i] = '\0';
                *state = STATE_IDLE;
                return EVENT_STRING;
            }
            //5. Single or Multi-Line Comment
            else if(ch == '/')
            {
                next_ch = fgetc(fp);

                if(next_ch == '/')
                {
                    *state = STATE_SINGLE_LINE_COMMENT;
                    buffer[i++] = '/';
                    buffer[i++] = '/';
                    {
                        while((ch = fgetc(fp)) != EOF && ch != '\n')
                        {
                            buffer[i++] = ch;
                        }

                    }
                    if (ch != EOF)
                    {
                        ungetc(ch,fp);
                    }

                    buffer[i] = '\0';
                    *state = STATE_IDLE;
                    return EVENT_COMMENT;
                }
                else if(next_ch == '*')
                {
                    *state = STATE_MULTI_LINE_COMMENT;
                    buffer[i++] = '/';
                    buffer[i++] = '*';
                    
                    while((ch = fgetc(fp)) != EOF)
                    {
                        buffer[i++] = ch;
                        if (ch == '/' && buffer[i-2] == '*')
                        {
                            break;
                        }
                    }
                    buffer[i] = '\0';
                    *state = STATE_IDLE;
                    return EVENT_COMMENT;

                }
                else
                {
                    if(next_ch != EOF)
                    {
                        ungetc(next_ch,fp); 
                    }
                    buffer[i++] = '/';
                    buffer[i] = '\0';
                    return EVENT_REGULAR_EXP;
                }

            }
            else
            {
                buffer[i++] = ch;
                buffer[i] = '\0';
                return EVENT_REGULAR_EXP;
            }
        
        default:
            break;
    }
    return EVENT_NONE;
}



