#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

typedef struct {
    char *command;
    char *args_json;  // Store arguments as JSON string
} ParsedCommand;

typedef struct {
    ParsedCommand *commands;
    int count;
    int capacity;
} ParsedCommandList;

typedef struct {
    char *error_message;
} ParseResult;

// Function declarations
ParsedCommandList* parser_parse(TokenList *tokens);
void parser_free_commands(ParsedCommandList *cmd_list);
char* parser_generate_json(ParsedCommandList *cmd_list);

#endif // PARSER_H
