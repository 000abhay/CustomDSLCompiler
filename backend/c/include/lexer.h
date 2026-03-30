#ifndef LEXER_H
#define LEXER_H

#include <stdlib.h>
#include <string.h>

// Token types
typedef enum {
    TOK_LOAD, TOK_SAVE, TOK_DROP, TOK_DROPNA, TOK_FILLNA, TOK_RENAME,
    TOK_DROP_DUPLICATES, TOK_UNIQUE, TOK_HEAD, TOK_TAIL, TOK_SORT,
    TOK_RESET_INDEX, TOK_SET_INDEX, TOK_FILTER, TOK_QUERY, TOK_DESCRIBE,
    TOK_INFO, TOK_SHAPE, TOK_COLUMNS, TOK_DUPLICATE_ROWS, TOK_ISNULL,
    TOK_NOTNULL, TOK_VALUE_COUNTS, TOK_APPLY, TOK_MAP, TOK_REPLACE,
    TOK_STRIP, TOK_LOWER, TOK_UPPER, TOK_CONCAT, TOK_SPLIT, TOK_MERGE,
    TOK_JOIN, TOK_GROUPBY, TOK_PIVOT, TOK_MELT, TOK_AGGREGATE, TOK_SUM,
    TOK_MEAN, TOK_MEDIAN, TOK_MIN, TOK_MAX, TOK_COUNT, TOK_STD, TOK_VAR,
    TOK_CUMSUM, TOK_CUMPROD, TOK_SHIFT, TOK_ROLLING, TOK_PERCENTILE,
    TOK_CORR, TOK_COV, TOK_SAMPLE, TOK_REINDEX, TOK_TRANSPOSE, TOK_EXPLODE,
    TOK_STRING, TOK_NUMBER, TOK_IDENTIFIER, TOK_OPERATOR, TOK_AGG,
    TOK_TO, TOK_ON, TOK_SEMICOLON, TOK_EOF, TOK_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

typedef struct {
    Token *tokens;
    int count;
    int capacity;
} TokenList;

// Function declarations
TokenList* lexer_tokenize(const char *input);
void lexer_free_tokens(TokenList *token_list);
const char* lexer_token_type_to_string(TokenType type);

#endif // LEXER_H
