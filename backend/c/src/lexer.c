#include "lexer.h"
#include <ctype.h>

// Helper function to check if string matches keyword
static TokenType match_keyword(const char *word) {
    if (strcmp(word, "LOAD") == 0) return TOK_LOAD;
    if (strcmp(word, "SAVE") == 0) return TOK_SAVE;
    if (strcmp(word, "DROP") == 0) return TOK_DROP;
    if (strcmp(word, "DROPNA") == 0) return TOK_DROPNA;
    if (strcmp(word, "FILLNA") == 0) return TOK_FILLNA;
    if (strcmp(word, "RENAME") == 0) return TOK_RENAME;
    if (strcmp(word, "DROP_DUPLICATES") == 0) return TOK_DROP_DUPLICATES;
    if (strcmp(word, "UNIQUE") == 0) return TOK_UNIQUE;
    if (strcmp(word, "HEAD") == 0) return TOK_HEAD;
    if (strcmp(word, "TAIL") == 0) return TOK_TAIL;
    if (strcmp(word, "SORT") == 0) return TOK_SORT;
    if (strcmp(word, "RESET_INDEX") == 0) return TOK_RESET_INDEX;
    if (strcmp(word, "SET_INDEX") == 0) return TOK_SET_INDEX;
    if (strcmp(word, "FILTER") == 0) return TOK_FILTER;
    if (strcmp(word, "QUERY") == 0) return TOK_QUERY;
    if (strcmp(word, "DESCRIBE") == 0) return TOK_DESCRIBE;
    if (strcmp(word, "INFO") == 0) return TOK_INFO;
    if (strcmp(word, "SHAPE") == 0) return TOK_SHAPE;
    if (strcmp(word, "COLUMNS") == 0) return TOK_COLUMNS;
    if (strcmp(word, "DUPLICATE_ROWS") == 0) return TOK_DUPLICATE_ROWS;
    if (strcmp(word, "ISNULL") == 0) return TOK_ISNULL;
    if (strcmp(word, "NOTNULL") == 0) return TOK_NOTNULL;
    if (strcmp(word, "VALUE_COUNTS") == 0) return TOK_VALUE_COUNTS;
    if (strcmp(word, "APPLY") == 0) return TOK_APPLY;
    if (strcmp(word, "MAP") == 0) return TOK_MAP;
    if (strcmp(word, "REPLACE") == 0) return TOK_REPLACE;
    if (strcmp(word, "STRIP") == 0) return TOK_STRIP;
    if (strcmp(word, "LOWER") == 0) return TOK_LOWER;
    if (strcmp(word, "UPPER") == 0) return TOK_UPPER;
    if (strcmp(word, "CONCAT") == 0) return TOK_CONCAT;
    if (strcmp(word, "SPLIT") == 0) return TOK_SPLIT;
    if (strcmp(word, "MERGE") == 0) return TOK_MERGE;
    if (strcmp(word, "JOIN") == 0) return TOK_JOIN;
    if (strcmp(word, "GROUPBY") == 0) return TOK_GROUPBY;
    if (strcmp(word, "PIVOT") == 0) return TOK_PIVOT;
    if (strcmp(word, "MELT") == 0) return TOK_MELT;
    if (strcmp(word, "AGGREGATE") == 0) return TOK_AGGREGATE;
    if (strcmp(word, "SUM") == 0) return TOK_SUM;
    if (strcmp(word, "MEAN") == 0) return TOK_MEAN;
    if (strcmp(word, "MEDIAN") == 0) return TOK_MEDIAN;
    if (strcmp(word, "MIN") == 0) return TOK_MIN;
    if (strcmp(word, "MAX") == 0) return TOK_MAX;
    if (strcmp(word, "COUNT") == 0) return TOK_COUNT;
    if (strcmp(word, "STD") == 0) return TOK_STD;
    if (strcmp(word, "VAR") == 0) return TOK_VAR;
    if (strcmp(word, "CUMSUM") == 0) return TOK_CUMSUM;
    if (strcmp(word, "CUMPROD") == 0) return TOK_CUMPROD;
    if (strcmp(word, "SHIFT") == 0) return TOK_SHIFT;
    if (strcmp(word, "ROLLING") == 0) return TOK_ROLLING;
    if (strcmp(word, "PERCENTILE") == 0) return TOK_PERCENTILE;
    if (strcmp(word, "CORR") == 0) return TOK_CORR;
    if (strcmp(word, "COV") == 0) return TOK_COV;
    if (strcmp(word, "SAMPLE") == 0) return TOK_SAMPLE;
    if (strcmp(word, "REINDEX") == 0) return TOK_REINDEX;
    if (strcmp(word, "TRANSPOSE") == 0) return TOK_TRANSPOSE;
    if (strcmp(word, "EXPLODE") == 0) return TOK_EXPLODE;
    if (strcmp(word, "AGG") == 0) return TOK_AGG;
    if (strcmp(word, "TO") == 0) return TOK_TO;
    if (strcmp(word, "ON") == 0) return TOK_ON;
    return TOK_IDENTIFIER;
}

// Tokenize input string
TokenList* lexer_tokenize(const char *input) {
    TokenList *list = (TokenList*)malloc(sizeof(TokenList));
    list->count = 0;
    list->capacity = 100;
    list->tokens = (Token*)malloc(sizeof(Token) * list->capacity);

    int i = 0;
    while (i < strlen(input)) {
        // Skip whitespace
        if (isspace(input[i])) {
            i++;
            continue;
        }

        // Semicolon
        if (input[i] == ';') {
            Token tok = {TOK_SEMICOLON, strdup(";")};
            if (list->count >= list->capacity) {
                list->capacity *= 2;
                list->tokens = (Token*)realloc(list->tokens, sizeof(Token) * list->capacity);
            }
            list->tokens[list->count++] = tok;
            i++;
            continue;
        }

        // String literals (single or double quotes)
        if (input[i] == '\'' || input[i] == '"') {
            char quote = input[i];
            int start = ++i;
            while (i < strlen(input) && input[i] != quote) {
                i++;
            }
            int len = i - start;
            char *str = (char*)malloc(len + 1);
            strncpy(str, &input[start], len);
            str[len] = '\0';

            Token tok = {TOK_STRING, str};
            if (list->count >= list->capacity) {
                list->capacity *= 2;
                list->tokens = (Token*)realloc(list->tokens, sizeof(Token) * list->capacity);
            }
            list->tokens[list->count++] = tok;
            i++; // Skip closing quote
            continue;
        }

        // Identifiers and keywords
        if (isalpha(input[i]) || input[i] == '_') {
            int start = i;
            while (i < strlen(input) && (isalnum(input[i]) || input[i] == '_')) {
                i++;
            }
            int len = i - start;
            char *word = (char*)malloc(len + 1);
            strncpy(word, &input[start], len);
            word[len] = '\0';

            TokenType type = match_keyword(word);
            Token tok = {type, word};
            if (list->count >= list->capacity) {
                list->capacity *= 2;
                list->tokens = (Token*)realloc(list->tokens, sizeof(Token) * list->capacity);
            }
            list->tokens[list->count++] = tok;
            continue;
        }

        // Numbers
        if (isdigit(input[i])) {
            int start = i;
            while (i < strlen(input) && (isdigit(input[i]) || input[i] == '.')) {
                i++;
            }
            int len = i - start;
            char *num = (char*)malloc(len + 1);
            strncpy(num, &input[start], len);
            num[len] = '\0';

            Token tok = {TOK_NUMBER, num};
            if (list->count >= list->capacity) {
                list->capacity *= 2;
                list->tokens = (Token*)realloc(list->tokens, sizeof(Token) * list->capacity);
            }
            list->tokens[list->count++] = tok;
            continue;
        }

        // Operators
        if (strchr("<>=!&|+-*/%", input[i])) {
            int start = i;
            while (i < strlen(input) && strchr("<>=!&|+-*/%", input[i])) {
                i++;
            }
            int len = i - start;
            char *op = (char*)malloc(len + 1);
            strncpy(op, &input[start], len);
            op[len] = '\0';

            Token tok = {TOK_OPERATOR, op};
            if (list->count >= list->capacity) {
                list->capacity *= 2;
                list->tokens = (Token*)realloc(list->tokens, sizeof(Token) * list->capacity);
            }
            list->tokens[list->count++] = tok;
            continue;
        }

        // Unknown character
        i++;
    }

    // Add EOF token
    Token eof_tok = {TOK_EOF, strdup("")};
    if (list->count >= list->capacity) {
        list->capacity *= 2;
        list->tokens = (Token*)realloc(list->tokens, sizeof(Token) * list->capacity);
    }
    list->tokens[list->count++] = eof_tok;

    return list;
}

void lexer_free_tokens(TokenList *token_list) {
    if (token_list) {
        for (int i = 0; i < token_list->count; i++) {
            free(token_list->tokens[i].value);
        }
        free(token_list->tokens);
        free(token_list);
    }
}

const char* lexer_token_type_to_string(TokenType type) {
    switch (type) {
        case TOK_LOAD: return "LOAD";
        case TOK_SAVE: return "SAVE";
        case TOK_DROP: return "DROP";
        case TOK_DROPNA: return "DROPNA";
        case TOK_FILLNA: return "FILLNA";
        case TOK_RENAME: return "RENAME";
        case TOK_STRING: return "STRING";
        case TOK_NUMBER: return "NUMBER";
        case TOK_IDENTIFIER: return "IDENTIFIER";
        case TOK_OPERATOR: return "OPERATOR";
        case TOK_SEMICOLON: return "SEMICOLON";
        case TOK_EOF: return "EOF";
        default: return "UNKNOWN";
    }
}
