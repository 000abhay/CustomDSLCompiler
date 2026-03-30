package com.datascript.controller;

import com.datascript.service.DslProcessorService;
import com.datascript.service.FileStorageService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.multipart.MultipartFile;
import org.springframework.web.servlet.mvc.support.RedirectAttributes;
import org.springframework.core.io.Resource;
import org.springframework.core.io.UrlResource;

import java.io.IOException;
import java.net.MalformedURLException;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.HashMap;
import java.util.Map;

@Controller
public class ApiController {

    @Autowired
    private DslProcessorService dslProcessorService;

    @Autowired
    private FileStorageService fileStorageService;

    /**
     * Serve the main HTML page
     */
    @GetMapping("/")
    public String index() {
        return "forward:/index.html";
    }

    /**
     * Serve Documentation
     */
    @GetMapping("/Documentation.txt")
    @ResponseBody
    public String documentation() {
        return """
                ===== DataScript DSL Documentation =====

                LOAD;           - Load CSV file
                SAVE 'filename'; - Save output file
                DROP 'column';   - Drop a column
                FILTER 'condition'; - Filter rows
                RENAME 'old' TO 'new'; - Rename column
                DROPNA;         - Remove null values
                FILLNA 'value'; - Fill null values
                HEAD 5;         - First N rows
                TAIL 5;         - Last N rows
                SORT 'column';  - Sort by column
                UNIQUE 'column'; - Get unique values
                UPPER 'column'; - Convert to uppercase
                LOWER 'column'; - Convert to lowercase
                STRIP 'column'; - Remove whitespace
                REPLACE 'column' 'old' 'new'; - Replace values
                GROUPBY 'column' AGG 'sum'; - Group and aggregate
                DROP_DUPLICATES; - Remove duplicate rows
                DESCRIBE;       - Get basic statistics
                COLUMNS;        - List all columns
                SHAPE;          - Get dimensions

                Example:
                LOAD;
                DROP 'unnecessary_column';
                FILTER 'age > 30';
                GROUPBY 'department' AGG 'count';
                SAVE 'output.csv';
                """;
    }

    /**
     * Process DSL script on uploaded file
     */
    @PostMapping("/run-script")
    @ResponseBody
    public ResponseEntity<?> runScript(@RequestParam("file") MultipartFile file,
                                       @RequestParam("script") String script) {
        try {
            // Validate inputs
            if (file.isEmpty()) {
                return ResponseEntity.badRequest().body(createErrorResponse("File is empty"));
            }

            if (script == null || script.trim().isEmpty()) {
                return ResponseEntity.badRequest().body(createErrorResponse("Script is empty"));
            }

            // Save uploaded file
            String uploadedFile = fileStorageService.saveUploadedFile(file);

            // Process script
            String processedFile = dslProcessorService.processScript(uploadedFile, script);

            // Clean up uploaded file
            fileStorageService.deleteUploadedFile(uploadedFile);

            // Return success response
            Map<String, Object> response = new HashMap<>();
            response.put("success", true);
            response.put("filename", new Path[]{Paths.get(processedFile)}.toString());

            return ResponseEntity.ok(response);

        } catch (IllegalArgumentException e) {
            return ResponseEntity.badRequest().body(createErrorResponse(e.getMessage()));
        } catch (Exception e) {
            e.printStackTrace();
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                    .body(createErrorResponse("Failed to process script: " + e.getMessage()));
        }
    }

    /**
     * Download processed file
     */
    @GetMapping("/download/{filename}")
    public ResponseEntity<?> downloadFile(@PathVariable String filename) {
        try {
            // Validate filename
            if (!fileStorageService.fileExists(filename)) {
                return ResponseEntity.status(HttpStatus.NOT_FOUND)
                        .body(createErrorResponse("File not found"));
            }

            // Get file bytes
            byte[] fileBytes = fileStorageService.getFileBytes(filename);

            // Determine content type
            String contentType = "application/octet-stream";
            if (filename.endsWith(".csv")) {
                contentType = "text/csv";
            } else if (filename.endsWith(".json")) {
                contentType = "application/json";
            } else if (filename.endsWith(".xlsx")) {
                contentType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
            }

            return ResponseEntity.ok()
                    .header(HttpHeaders.CONTENT_DISPOSITION, "attachment; filename=\"" + filename + "\"")
                    .header(HttpHeaders.CONTENT_TYPE, contentType)
                    .body(fileBytes);

        } catch (IOException e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                    .body(createErrorResponse("Failed to download file: " + e.getMessage()));
        }
    }

    /**
     * Health check endpoint
     */
    @GetMapping("/health")
    @ResponseBody
    public ResponseEntity<?> health() {
        Map<String, String> response = new HashMap<>();
        response.put("status", "UP");
        response.put("service", "DataScript DSL Compiler");
        return ResponseEntity.ok(response);
    }

    /**
     * Helper method to create error response
     */
    private Map<String, Object> createErrorResponse(String message) {
        Map<String, Object> response = new HashMap<>();
        response.put("success", false);
        response.put("error", message);
        return response;
    }
}
