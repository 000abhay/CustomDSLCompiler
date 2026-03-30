#include "jni_bridge.h"
#include "lexer.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>

// Helper function to convert TokenList to JSON
static char* tokens_to_json(TokenList *tokens) {
    int total_size = 2000;
    char *json = (char*)malloc(total_size);
    int pos = 0;

    pos += snprintf(&json[pos], total_size - pos, "[");

    for (int i = 0; i < tokens->count; i++) {
        if (i > 0) {
            pos += snprintf(&json[pos], total_size - pos, ",");
        }

        // Expand buffer if needed
        if (pos > total_size - 500) {
            total_size *= 2;
            json = (char*)realloc(json, total_size);
        }

        Token *tok = &tokens->tokens[i];
        pos += snprintf(&json[pos], total_size - pos,
                       "{\"type\":\"%s\",\"value\":\"%s\"}",
                       lexer_token_type_to_string(tok->type),
                       tok->value);
    }

    pos += snprintf(&json[pos], total_size - pos, "]");
    json[pos] = '\0';

    return json;
}

// JNI: Tokenize input
JNIEXPORT jstring JNICALL Java_com_datascript_compiler_CCompilerBridge_tokenize
  (JNIEnv *env, jobject obj, jstring input) {

    // Convert Java string to C string
    const char *c_input = (*env)->GetStringUTFChars(env, input, 0);

    // Tokenize
    TokenList *tokens = lexer_tokenize(c_input);

    // Convert to JSON
    char *json_output = tokens_to_json(tokens);

    // Create Java string
    jstring result = (*env)->NewStringUTF(env, json_output);

    // Cleanup
    free(json_output);
    lexer_free_tokens(tokens);
    (*env)->ReleaseStringUTFChars(env, input, c_input);

    return result;
}

// JNI: Parse tokens
JNIEXPORT jstring JNICALL Java_com_datascript_compiler_CCompilerBridge_parse
  (JNIEnv *env, jobject obj, jstring input) {

    // Convert Java string to C string
    const char *c_input = (*env)->GetStringUTFChars(env, input, 0);

    // Tokenize first
    TokenList *tokens = lexer_tokenize(c_input);

    // Parse
    ParsedCommandList *commands = parser_parse(tokens);

    // Generate JSON output
    char *json_output = parser_generate_json(commands);

    // Create Java string
    jstring result = (*env)->NewStringUTF(env, json_output);

    // Cleanup
    free(json_output);
    parser_free_commands(commands);
    lexer_free_tokens(tokens);
    (*env)->ReleaseStringUTFChars(env, input, c_input);

    return result;
}
