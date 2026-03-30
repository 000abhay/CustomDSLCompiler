# DataScript Compiler - Quick Start Guide

## 🚀 Getting Started (5 minutes)

### Prerequisites
- **Java:** JDK 11+ ([download](https://www.oracle.com/java/technologies/downloads/))
- **Maven:** 3.6+ ([download](https://maven.apache.org/download.cgi))
- **C Compiler:** GCC/Clang (usually pre-installed)
- **CMake:** 3.10+ ([download](https://cmake.org/download/))

Verify installations:
```bash
java -version      # Should show Java 11+
mvn -version       # Should show Maven 3.6+
gcc --version      # Should show GCC version
cmake --version    # Should show CMake 3.10+
```

---

## 📦 Build & Run (2 steps)

### Step 1: Build C Compiler Core (1 min)
```bash
cd backend/c
cmake .
make
```

**Expected output:** Creates `libdsl_compiler.so` (Linux/Mac)

### Step 2: Run Java Backend (1 min)
```bash
cd backend/java
mvn clean package
mvn spring-boot:run
```

**Expected output:**
```
...
Started DslCompilerApplication in X seconds
Tomcat started on port(s): 8080
```

---

## ✅ Access Application

Open your browser:
```
http://localhost:8080/
```

### Test the Application
1. **Create test CSV:** Save as `test.csv`:
   ```
   name,age,city
   Alice,28,NYC
   Bob,32,LA
   Charlie,25,NYC
   ```

2. **Enter DSL Script:**
   ```
   LOAD;
   FILTER 'age > 25';
   GROUPBY 'city' AGG 'count';
   SAVE 'output.csv';
   ```

3. **Click "Run Script" → Download Result**

---

## 📁 Project Structure

```
backend/
├── c/               # C Compiler Core (Lexer + Parser)
│   ├── CMakeLists.txt
│   ├── src/         # lexer.c, parser.c, jni_bridge.c
│   └── include/     # .h header files
│
├── java/            # Spring Boot REST API
│   ├── pom.xml      # Maven dependencies
│   ├── src/main/
│   │   ├── java/com/datascript/
│   │   │   ├── DslCompilerApplication.java
│   │   │   ├── controller/ApiController.java
│   │   │   ├── service/DslProcessorService.java
│   │   │   ├── service/FileStorageService.java
│   │   │   └── compiler/CCompilerBridge.java
│   │   └── resources/
│   │       ├── application.properties
│   │       └── static/  # Frontend (index.html, script.js, styles.css)
│   └── target/      # Compiled JAR
│
├── processed/       # Output files
└── uploads/        # Temporary input files (auto-created)
```

---

## 🔄 Workflow

### For C Changes (Lexer/Parser)
```bash
# 1. Edit backend/c/src/*.c or backend/c/include/*.h
# 2. Rebuild C library
cd backend/c && cmake . && make

# 3. Rebuild Java (picks up new library)
cd ../java && mvn clean package
```

### For Java Changes (API/Services)
```bash
cd backend/java
mvn clean package
mvn spring-boot:run
```

### For Frontend Changes
```bash
# 1. Edit backend/java/src/main/resources/static/index.html (or other files)
# 2. Changes are live immediately (no rebuild needed)
# 3. Just refresh browser
```

---

## 🐛 Troubleshooting

### "Failed to load C library"
```
→ Make sure C code is compiled: cd backend/c && cmake . && make
→ Check libdsl_compiler.so exists: ls -la backend/java/src/main/resources/lib/
```

### "Port 8080 already in use"
```bash
# Use different port:
mvn spring-boot:run -Dspring-boot.run.arguments="--server.port=9090"
# Or kill process on 8080:
lsof -i :8080  # Find process ID
kill -9 <PID>  # Kill it
```

### "File upload failed"
```
→ Check permissions: chmod 777 backend/uploads backend/processed
→ Check disk space: df -h
→ Verify max upload size in application.properties (default 10MB)
```

### "CSS/JavaScript not loading"
```
→ Files are in: backend/java/src/main/resources/static/
→ Make sure you rebuilt Java: mvn clean package
→ Clear browser cache: Ctrl+Shift+Delete
```

---

## 🧪 Test Endpoints

### Health Check
```bash
curl http://localhost:8080/health
```

### Get Documentation
```bash
curl http://localhost:8080/Documentation.txt
```

### Process File (using curl)
```bash
curl -X POST http://localhost:8080/run-script \
  -F "file=@test.csv" \
  -F "script=LOAD; DROP 'age'; SAVE 'out.csv';"
```

---

## 📝 DSL Command Examples

### Drop Columns
```
DROP 'column_name';
```

### Filter Data
```
FILTER 'age > 30';
```

### Rename Columns
```
RENAME 'old_name' TO 'new_name';
```

### String Operations
```
UPPER 'column_name';    # Convert to uppercase
LOWER 'column_name';    # Convert to lowercase
STRIP 'column_name';    # Remove whitespace
REPLACE 'column_name' 'old' 'new';
```

### Grouping
```
GROUPBY 'column_name' AGG 'sum';    # count, sum, mean, etc.
```

### Data Inspection
```
HEAD 10;        # First 10 rows
TAIL 5;         # Last 5 rows
DESCRIBE;       # Statistics
COLUMNS;        # List columns
SHAPE;          # Dimensions
```

### Complete Example
```
LOAD;
DROP 'id';
FILTER 'salary > 50000';
RENAME 'dept' TO 'department';
UPPER 'department';
GROUPBY 'department' AGG 'count';
SAVE 'departments.csv';
```

---

## 🚢 Deployment

### Create JAR for Production
```bash
cd backend/java
mvn -DskipTests clean package
# JAR is at: target/dsl-compiler-1.0.0.jar
```

### Run JAR
```bash
# Make sure C library is in classpath
java -jar target/dsl-compiler-1.0.0.jar
```

### Docker (Optional)
```dockerfile
FROM openjdk:11-jre
COPY backend/java/target/dsl-compiler-1.0.0.jar app.jar
RUN apt-get install -y libdc1394-22  # For libc6
ENTRYPOINT ["java", "-jar", "app.jar"]
```

---

## 🔗 Useful Links

- [Spring Boot Docs](https://spring.io/projects/spring-boot)
- [Maven Docs](https://maven.apache.org/)
- [JNI Tutorial](https://docs.oracle.com/javase/tutorial/jni/)
- [C Reference](https://en.cppreference.com/)

---

## 📞 Support

- **Issues?** Check ARCHITECTURE.md for detailed info
- **Questions?** Review backend README.md
- **Debugging?** Enable logs in application.properties (logging.level.root=DEBUG)

---

**Version:** 1.0.0-refactor | **Last Updated:** 2026-03-30
