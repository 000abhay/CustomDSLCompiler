#include "parser.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    TokenList *tokens;
    int current;
} Parser;

// Helper functions
static Token* parser_peek(Parser *p) {
    if (p->current < p->tokens->count) {
        return &p->tokens->tokens[p->current];
    }
    return NULL;
}

static Token* parser_next(Parser *p) {
    if (p->current < p->tokens->count) {
        return &p->tokens->tokens[p->current++];
    }
    return NULL;
}

static char* parser_read_until_semicolon(Parser *p, int start_idx) {
    int size = 256;
    char *buffer = (char*)malloc(size);
    int pos = 0;

    while (p->current < p->tokens->count) {
        Token *tok = &p->tokens->tokens[p->current];
        if (tok->type == TOK_SEMICOLON) {
            p->current++;
            break;
        }

        const char *val = tok->value;
        int needed = pos + strlen(val) + 2;
        if (needed > size) {
            size *= 2;
            buffer = (char*)realloc(buffer, size);
        }

        if (pos > 0) {
            buffer[pos++] = ' ';
        }
        strcpy(&buffer[pos], val);
        pos += strlen(val);

        p->current++;
    }

    buffer[pos] = '\0';
    return buffer;
}

// Parse DSL commands
ParsedCommandList* parser_parse(TokenList *tokens) {
    ParsedCommandList *list = (ParsedCommandList*)malloc(sizeof(ParsedCommandList));
    list->count = 0;
    list->capacity = 50;
    list->commands = (ParsedCommand*)malloc(sizeof(ParsedCommand) * list->capacity);

    Parser p;
    p.tokens = tokens;
    p.current = 0;

    while (p.current < tokens->count) {
        Token *tok = parser_peek(&p);

        if (!tok || tok->type == TOK_EOF) {
            break;
        }

        if (tok->type == TOK_SEMICOLON) {
            parser_next(&p);
            continue;
        }

        ParsedCommand cmd;

        switch (tok->type) {
            case TOK_LOAD:
                parser_next(&p);
                cmd.command = strdup("LOAD");
                cmd.args_json = strdup("{}");
                break;

            case TOK_SAVE:
                parser_next(&p);
                cmd.command = strdup("SAVE");
                // Read filename until semicolon
                Token *next = parser_peek(&p);
                if (next && next->type == TOK_STRING) {
                    char *filename = strdup(next->value);
                    parser_next(&p);
                    int size = strlen(filename) + 50;
                    cmd.args_json = (char*)malloc(size);
                    snprintf(cmd.args_json, size, "{\"filename\":\"%s\"}", filename);
                    free(filename);
                } else {
                    cmd.args_json = strdup("{}");
                }
                break;

            case TOK_DROP:
                parser_next(&p);
                cmd.command = strdup("DROP");
                next = parser_peek(&p);
                if (next && next->type == TOK_STRING) {
                    char *col = strdup(next->value);
                    parser_next(&p);
                    int size = strlen(col) + 50;
                    cmd.args_json = (char*)malloc(size);
                    snprintf(cmd.args_json, size, "{\"column\":\"%s\"}", col);
                    free(col);
                } else {
                    cmd.args_json = strdup("{}");
                }
                break;

            case TOK_FILTER:
                parser_next(&p);
                cmd.command = strdup("FILTER");
                char *condition = parser_read_until_semicolon(&p, p.current);
                int size = strlen(condition) + 50;
                cmd.args_json = (char*)malloc(size);
                snprintf(cmd.args_json, size, "{\"condition\":\"%s\"}", condition);
                free(condition);
                break;

            case TOK_RENAME:
                parser_next(&p);
                cmd.command = strdup("RENAME");
                next = parser_peek(&p);
                if (next && next->type == TOK_STRING) {
                    char *old_name = strdup(next->value);
                    parser_next(&p);

                    // Look for TO keyword
                    Token *to_tok = parser_peek(&p);
                    if (to_tok && to_tok->type == TOK_TO) {
                        parser_next(&p);
                        Token *new_tok = parser_peek(&p);
                        if (new_tok && new_tok->type == TOK_STRING) {
                            char *new_name = strdup(new_tok->value);
                            parser_next(&p);
                            size = strlen(old_name) + strlen(new_name) + 100;
                            cmd.args_json = (char*)malloc(size);
                            snprintf(cmd.args_json, size, "{\"old_name\":\"%s\",\"new_name\":\"%s\"}", old_name, new_name);
                            free(new_name);
                        } else {
                            cmd.args_json = strdup("{}");
                        }
                    } else {
                        cmd.args_json = strdup("{}");
                    }
                    free(old_name);
                } else {
                    cmd.args_json = strdup("{}");
                }
                break;

            case TOK_GROUPBY:
                parser_next(&p);
                cmd.command = strdup("GROUPBY");
                next = parser_peek(&p);
                if (next && next->type == TOK_STRING) {
                    char *col = strdup(next->value);
                    parser_next(&p);

                    // Look for AGG keyword
                    Token *agg_tok = parser_peek(&p);
                    char *agg_func = "sum";
                    if (agg_tok && agg_tok->type == TOK_AGG) {
                        parser_next(&p);
                        Token *func_tok = parser_peek(&p);
                        if (func_tok && func_tok->type == TOK_STRING) {
                            agg_func = func_tok->value;
                            parser_next(&p);
                        }
                    }

                    size = strlen(col) + strlen(agg_func) + 100;
                    cmd.args_json = (char*)malloc(size);
                    snprintf(cmd.args_json, size, "{\"column\":\"%s\",\"agg_func\":\"%s\"}", col, agg_func);
                    free(col);
                } else {
                    cmd.args_json = strdup("{}");
                }
                break;

            default:
                parser_next(&p);
                cmd.command = strdup("UNKNOWN");
                cmd.args_json = strdup("{}");
                break;
        }

        if (list->count >= list->capacity) {
            list->capacity *= 2;
            list->commands = (ParsedCommand*)realloc(list->commands, sizeof(ParsedCommand) * list->capacity);
        }
        list->commands[list->count++] = cmd;
    }

    return list;
}

void parser_free_commands(ParsedCommandList *cmd_list) {
    if (cmd_list) {
        for (int i = 0; i < cmd_list->count; i++) {
            free(cmd_list->commands[i].command);
            free(cmd_list->commands[i].args_json);
        }
        free(cmd_list->commands);
        free(cmd_list);
    }
}

// Generate JSON output from parsed commands
char* parser_generate_json(ParsedCommandList *cmd_list) {
    int total_size = 1000;
    char *json = (char*)malloc(total_size);
    int pos = 0;

    pos += snprintf(&json[pos], total_size - pos, "[");

    for (int i = 0; i < cmd_list->count; i++) {
        if (i > 0) {
            pos += snprintf(&json[pos], total_size - pos, ",");
        }

        // Expand buffer if needed
        if (pos > total_size - 500) {
            total_size *= 2;
            json = (char*)realloc(json, total_size);
        }

        pos += snprintf(&json[pos], total_size - pos,
                       "{\"command\":\"%s\",\"args\":%s}",
                       cmd_list->commands[i].command,
                       cmd_list->commands[i].args_json);
    }

    pos += snprintf(&json[pos], total_size - pos, "]");
    json[pos] = '\0';

    return json;
}
