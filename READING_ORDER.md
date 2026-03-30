# C FILES - READ IN THIS EXACT ORDER

Follow this reading order to understand the complete data flow.

## 📍 STEP 1: `backend/c/include/lexer.h` (5 min read)

**Purpose:** Understand the TOKEN data structure

**What to look for:**
```c
typedef enum {
    TOK_LOAD, TOK_SAVE, TOK_DROP, TOK_UPPER, TOK_LOWER, ...
} TokenType;

typedef struct {
    TokenType type;      // e.g., TOK_DROP
    char *value;         // e.g., "DROP"
} Token;

typedef struct {
    Token *tokens;
    int count;
} TokenList;
```

**Key insight:** Every piece of text becomes a TOKEN with a TYPE and VALUE

---

## 📍 STEP 2: `backend/c/include/parser.h` (5 min read)

**Purpose:** Understand the PARSED COMMAND data structure

**What to look for:**
```c
typedef struct {
    char *command;       // e.g., "DROP"
    char *args_json;     // e.g., "{\"column\":\"age\"}"
} ParsedCommand;

typedef struct {
    ParsedCommand *commands;
    int count;
} ParsedCommandList;
```

**Key insight:** Tokens become COMMANDS with JSON arguments

---

## 📍 STEP 3: `backend/c/src/lexer.c` (15 min read)

**Purpose:** Understand TOKENIZATION (text → tokens)

**What to look for:**

### Function `match_keyword()` (lines ~5-100)
```c
static TokenType match_keyword(const char *word) {
    if (strcmp(word, "LOAD") == 0) return TOK_LOAD;
    if (strcmp(word, "DROP") == 0) return TOK_DROP;
    if (strcmp(word, "SAVE") == 0) return TOK_SAVE;
    // ... 47 more checks ...
    return TOK_IDENTIFIER;
}
```

**This is just string matching!** 50 IF statements.

### Function `lexer_tokenize()` (lines ~101-200)
Scans input character by character:
- `';'` → create `TOK_SEMICOLON`
- `'\''` → extract string → `TOK_STRING`
- `'0'-'9'` → extract number → `TOK_NUMBER`
- `'a'-'z'` → extract word, match keyword
- `'<', '>', '=', '!'` → `TOK_OPERATOR`

**Example trace:**
```
Input: "DROP 'age';"

Step 1: Read 'D','R','O','P'
        → match_keyword("DROP")
        → Token{TOK_DROP, "DROP"}

Step 2: Read '\''
        → start string extraction

Step 3: Read 'a','g','e'
        → Token{TOK_STRING, "age"}

Step 4: Read '\''
        → end string

Step 5: Read ';'
        → Token{TOK_SEMICOLON, ";"}

Output: [{TOK_DROP, "DROP"}, {TOK_STRING, "age"}, {TOK_SEMICOLON, ";"}]
```

**Key insight:** This converts raw text into a clean token stream

---

## 📍 STEP 4: `backend/c/src/parser.c` (20 min read)

**Purpose:** Understand PARSING (tokens → structured commands)

**What to look for:**

### Helper functions (lines ~1-30)
```c
static Token* parser_peek(Parser *p)  // Look at next token (don't move)
static Token* parser_next(Parser *p)  // Get token and advance
```

### Main function `parser_parse()` (lines ~31-200)
Uses a massive switch statement:

```c
switch (tok->type) {
    case TOK_LOAD:
        cmd.command = "LOAD";
        cmd.args_json = "{}";
        break;

    case TOK_DROP:
        parser_next();  // Skip DROP token
        Token *col = parser_peek();  // Look at next token
        if (col->type == TOK_STRING) {
            cmd.command = "DROP";
            cmd.args_json = "{\"column\": \"age\"}";
        }
        break;

    case TOK_RENAME:
        old_token = parser_peek();  // First param
        skip to TO token
        new_token = parser_peek();  // Second param
        cmd.args_json = "{\"old_name\": \"...\", \"new_name\": \"...\"}";
        break;

    case TOK_GROUPBY:
        column = parser_peek();
        skip to AGG token
        function = parser_peek();
        cmd.args_json = "{\"column\": \"...\", \"agg_func\": \"...\"}";
        break;

    // ... 50+ more cases ...
}
```

### Function `parser_generate_json()` (lines ~201-250)
Converts command list to JSON:
```c
// Input: ParsedCommand array
// Output: "[{\"command\":\"DROP\",\"args\":{\"column\":\"age\"}}, ...]"
```

**Example trace:**
```
Input token array: [{DROP}, {STRING,"age"}, {SEMICOLON}]

Loop iteration 1:
  tok->type = TOK_DROP
  case TOK_DROP:
    Skip DROP token
    Peek at next: {STRING, "age"}
    Create: cmd.command = "DROP"
            cmd.args_json = "{\"column\": \"age\"}"

Output:
[
  {"command": "DROP", "args": {"column": "age"}}
]
```

**Key insight:** This extracts parameters and creates structured JSON

---

## 📍 STEP 5: `backend/c/include/jni_bridge.h` (3 min read)

**Purpose:** Understand the JNI function signatures

**What to look for:**
```c
jstring Java_com_datascript_compiler_CCompilerBridge_tokenize(
    JNIEnv *env, jobject obj, jstring javaInputString
);

jstring Java_com_datascript_compiler_CCompilerBridge_parse(
    JNIEnv *env, jobject obj, jstring javaInputString
);
```

JNI Naming: `Java_[package]_[class]_[method]`

These are the functions Java calls!

---

## 📍 STEP 6: `backend/c/src/jni_bridge.c` (15 min read)

**Purpose:** Understand how Java and C connect

**What to look for:**

### Function `tokenize()` (lines ~1-40)
```c
jstring tokenize_impl(JNIEnv *env, jstring javaInputString) {
    // 1. Convert Java string → C string
    const char *c_input = (*env)->GetStringUTFChars(
        env, javaInputString, 0
    );

    // 2. Call C lexer (from STEP 3)
    TokenList *tokens = lexer_tokenize(c_input);

    // 3. Convert tokens to JSON
    char *json = tokens_to_json(tokens);

    // 4. Create Java string to return
    jstring result = (*env)->NewStringUTF(env, json);

    // 5. Free C memory
    free(json);
    lexer_free_tokens(tokens);
    (*env)->ReleaseStringUTFChars(env, javaInputString, c_input);

    return result;  // Send back to Java
}
```

### Function `parse()` (lines ~41-100)
Same pattern, but also calls parser:

```c
jstring parse_impl(JNIEnv *env, jstring javaInputString) {
    const char *c_input = GetStringUTFChars(...);

    // Step 1: Tokenize (calls STEP 3)
    TokenList *tokens = lexer_tokenize(c_input);

    // Step 2: Parse (calls STEP 4)
    ParsedCommandList *cmds = parser_parse(tokens);

    // Step 3: Generate JSON
    char *json = parser_generate_json(cmds);

    // Step 4: Return to Java
    jstring result = NewStringUTF(json);

    // Step 5: Free everything
    free(json);
    parser_free_commands(cmds);
    lexer_free_tokens(tokens);

    return result;
}
```

**Call sequence inside `parse()`:**
```
Java input string
    ↓ GetStringUTFChars()
    ↓ "LOAD; DROP 'age';" (C string)
    ↓ lexer_tokenize() [STEP 3]
    ↓ [{LOAD}, {DROP}, {STRING,"age"}] (tokens)
    ↓ parser_parse() [STEP 4]
    ↓ [{"LOAD", {}}, {"DROP", {col:"age"}}] (commands)
    ↓ parser_generate_json()
    ↓ "[{\"command\":\"LOAD\",...}]" (JSON string)
    ↓ NewStringUTF()
    ↓ Return to Java
```

**Key insight:** This is the ORCHESTRATOR - it calls lexer, then parser, converts to JSON, and returns to Java

---

## 📍 STEP 7: `backend/c/CMakeLists.txt` (3 min skim)

**Purpose:** Show how files compile together

**What to look for:**
```cmake
find_package(Java)
find_package(JNI)

add_library(dsl_compiler SHARED
    src/lexer.c         # From STEP 3
    src/parser.c        # From STEP 4
    src/jni_bridge.c    # From STEP 6
)

target_link_libraries(dsl_compiler ${JNI_LIBRARIES})
```

**Output:** `libdsl_compiler.so` (shared library that Java loads)

---

## 🎯 COMPLETE FLOW DIAGRAM

```
FRONTEND USER INPUT
        ↓
   "LOAD; DROP 'age'; UPPER 'name'; SAVE 'out.csv';"
        ↓
   [STEP 6] Java calls: bridge.parse(dslString)
        ↓
   [STEP 6 → STEP 3] Call lexer_tokenize()
        ↓
   [STEP 1 data structure] TokenList:
   [{LOAD, "LOAD"}, {SEMICOLON, ";"}, {DROP, "DROP"},
    {STRING, "age"}, {SEMICOLON, ";"}, {UPPER, "UPPER"},
    {STRING, "name"}, {SEMICOLON, ";"}, {SAVE, "SAVE"},
    {STRING, "out.csv"}, {SEMICOLON, ";"}]
        ↓
   [STEP 6 → STEP 4] Call parser_parse()
        ↓
   [STEP 2 data structure] ParsedCommandList:
   [
     {"LOAD", "{}"},
     {"DROP", "{\"column\":\"age\"}"},
     {"UPPER", "{\"column\":\"name\"}"},
     {"SAVE", "{\"filename\":\"out.csv\"}"}
   ]
        ↓
   [STEP 6] Call parser_generate_json()
        ↓
   JSON String:
   "[{\"command\":\"LOAD\",\"args\":{}},
     {\"command\":\"DROP\",\"args\":{\"column\":\"age\"}},
     {\"command\":\"UPPER\",\"args\":{\"column\":\"name\"}},
     {\"command\":\"SAVE\",\"args\":{\"filename\":\"out.csv\"}}]"
        ↓
   [STEP 6] Return to Java
        ↓
   Java executes each command:
   - Load data
   - Drop column 'age'
   - Convert 'name' to uppercase
   - Save to 'out.csv'
```

---

## ⏱️ READING TIME GUIDE

- **STEP 1** (lexer.h): 5 minutes
- **STEP 2** (parser.h): 5 minutes
- **STEP 3** (lexer.c): 15 minutes - **READ THIS CAREFULLY**
- **STEP 4** (parser.c): 20 minutes - **READ THIS CAREFULLY**
- **STEP 5** (jni_bridge.h): 3 minutes
- **STEP 6** (jni_bridge.c): 15 minutes
- **STEP 7** (CMakeLists.txt): 3 minutes

**Total: ~66 minutes**

---

## 🎓 TIPS FOR READING

1. **Don't memorize** - understand the flow
2. **lexer.c is easiest** (just string matching)
3. **parser.c is harder** (switch + parameter logic)
4. **Trace one example** through all files:
   - Input: `"DROP 'age';"`
   - Follow step-by-step what happens
5. **Use the diagrams** above to understand the big picture

---

## 📚 AFTER READING

Once you understand the flow, you'll know:
- ✅ How text becomes tokens
- ✅ How tokens become commands
- ✅ How commands become JSON
- ✅ How Java calls C code
- ✅ How everything compiles together

**That's the entire compiler frontend!**
