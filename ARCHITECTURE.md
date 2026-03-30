# DataScript Compiler - Java/Spring Boot + C Backend

This is a refactored version of the DataScript Compiler with:
- **Backend:** Java/Spring Boot for REST API and file handling
- **Compiler Core:** C language for lexer, parser, and DSL operations
- **Frontend:** HTML/CSS/JavaScript (unchanged)
- **Integration:** JNI (Java Native Interface) for direct Java-to-C calls

## Architecture Overview

```
backend/
├── java/              # Spring Boot REST API application
│   ├── pom.xml        # Maven configuration
│   └── src/main/
│       ├── java/com/datascript/
│       │   ├── DslCompilerApplication.java    # Main entry point
│       │   ├── controller/ApiController.java  # REST endpoints
│       │   ├── service/                       # Business logic
│       │   │   ├── DslProcessorService.java   # DSL execution
│       │   │   └── FileStorageService.java    # File handling
│       │   └── compiler/CCompilerBridge.java  # JNI wrapper
│       └── resources/
│           ├── application.properties         # Configuration
│           └── static/                        # Frontend files
│
├── c/                 # Core DSL compiler in C
│   ├── CMakeLists.txt # Build configuration
│   ├── src/
│   │   ├── lexer.c         # Tokenization
│   │   ├── parser.c        # Parsing DSL commands
│   │   └── jni_bridge.c    # Java-C integration
│   └── include/
│       ├── lexer.h
│       ├── parser.h
│       └── jni_bridge.h
│
├── processed/         # Output file storage
└── uploads/          # Temporary upload storage (auto-created)
```

## Prerequisites

- **Java:** JDK 11 or higher
- **Maven:** 3.6.0 or higher
- **C Compiler:** GCC/Clang
- **CMake:** 3.10 or higher

## Setup & Installation

### Step 1: Build the C Library

```bash
cd backend/c
cmake .
make
```

This generates `libdsl_compiler.so` (Linux), `.dylib` (macOS), or `.dll` (Windows) in `backend/java/src/main/resources/lib/`

### Step 2: Build and Run Java Backend

```bash
cd backend/java
mvn clean package
mvn spring-boot:run
```

Or run the JAR file:
```bash
cd backend/java
mvn clean package
java -jar target/dsl-compiler-1.0.0.jar
```

### Step 3: Access the Application

Open your browser and navigate to:
```
http://127.0.0.1:8080/
```

## API Endpoints

### GET `/`
Serves the frontend HTML page.

### POST `/run-script`
Processes uploaded file with DSL script.

**Request:**
```
Content-Type: multipart/form-data
- file: CSV/JSON/XLSX file
- script: DSL commands (string)
```

**Response:**
```json
{
  "success": true,
  "filename": "processed_<uuid>_output.csv"
}
```

### GET `/download/{filename}`
Downloads the processed file.

### GET `/health`
Health check endpoint.

```json
{
  "status": "UP",
  "service": "DataScript DSL Compiler"
}
```

## DSL Commands

The compiler supports 50+ operations:

- **I/O:** `LOAD`, `SAVE`
- **Columns:** `DROP`, `RENAME`, `COLUMNS`
- **Rows:** `FILTER`, `HEAD`, `TAIL`, `DROPNA`, `FILLNA`
- **Statistics:** `DESCRIBE`, `SHAPE`, `COUNT`, `SUM`, `MEAN`, `MAX`, `MIN`
- **String Ops:** `UPPER`, `LOWER`, `STRIP`, `REPLACE`, `CONCAT`, `SPLIT`
- **Advanced:** `GROUPBY`, `SORT`, `UNIQUE`, `DROP_DUPLICATES`, `SORT`

**Example DSL Script:**
```
LOAD;
DROP 'unnecessary_column';
RENAME 'old_name' TO 'new_name';
FILTER 'age > 30';
GROUPBY 'department' AGG 'sum';
SAVE 'output.csv';
```

## Configuration

Edit `backend/java/src/main/resources/application.properties` to customize:

```properties
server.port=8080                         # Server port
spring.servlet.multipart.max-file-size=10MB  # Max upload size
file.upload-dir=backend/uploads          # Upload directory
file.processed-dir=backend/processed     # Output directory
```

## Development Notes

### Adding New DSL Commands

1. **Lexer (C):** Add token type in `backend/c/include/lexer.h`
2. **Lexer (C):** Add pattern matching in `backend/c/src/lexer.c`
3. **Parser (C):** Add parsing logic in `backend/c/src/parser.c`
4. **Service (Java):** Add execution logic in `DslProcessorService.executeCommand()`

### Recompiling C Library

After modifying C code:
```bash
cd backend/c
cmake . --fresh
make
```

Then rebuild the Java application:
```bash
cd backend/java
mvn clean package
```

## Troubleshooting

### C Library Not Loading
- Ensure C library was built: Check for `libdsl_compiler.so` in `backend/java/src/main/resources/lib/`
- Check `java.library.path`: Add `-Djava.library.path=backend/java/src/main/resources/lib/` JVM argument

### File Upload Issues
- Check file permissions on `backend/uploads/` and `backend/processed/`
- Verify max upload size in `application.properties`

### Build Errors
- Ensure JDK 11+ is installed: `java -version`
- Ensure Maven is installed: `mvn -version`
- For CMake issues on Windows, use Visual Studio generator: `cmake -G "Visual Studio 16 2019" .`

## Testing

### Manual Testing
1. Upload a CSV file
2. Enter DSL commands
3. Click "Run Script"
4. Download processed file

### Example Test Commands
```bash
# Health check
curl http://localhost:8080/health

# List commands
curl http://localhost:8080/Documentation.txt
```

## Future Enhancements

- [ ] Add more DSL commands in C
- [ ] Implement caching for parsed commands
- [ ] Add database support (SQLite/PostgreSQL)
- [ ] REST API documentation (Swagger)
- [ ] User authentication/authorization
- [ ] Session-based script history
- [ ] Performance profiling and optimization
- [ ] Unit tests for C and Java components

## License

MIT License - See LICENSE file for details

## Contributing

1. Create a feature branch from `main`
2. Make your changes
3. Submit a pull request with description

---

**Version:** 1.0.0 (Java + Spring Boot + C refactor)

**Last Updated:** 2026
