package com.datascript.service;

import org.json.JSONArray;
import org.json.JSONObject;
import com.datascript.compiler.CCompilerBridge;
import com.opencsv.CSVParser;
import com.opencsv.CSVParserBuilder;
import com.opencsv.CSVReader;
import com.opencsv.CSVReaderBuilder;
import com.opencsv.CSVWriter;
import org.apache.poi.ss.usermodel.Workbook;
import org.apache.poi.xssf.usermodel.XSSFWorkbook;
import org.springframework.stereotype.Service;

import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.*;

@Service
public class DslProcessorService {

    private final CCompilerBridge compiler;
    private final FileStorageService fileStorageService;

    public DslProcessorService(FileStorageService fileStorageService) {
        this.compiler = new CCompilerBridge();
        this.fileStorageService = fileStorageService;
    }

    /**
     * Process DSL script on uploaded file
     */
    public String processScript(String inputFile, String scriptContent) throws Exception {
        // Parse DSL script using C compiler
        JSONArray commands = compiler.parseAsJson(scriptContent);

        // Load data
        List<Map<String, String>> data = loadData(inputFile);

        // Execute commands
        for (int i = 0; i < commands.length(); i++) {
            JSONObject cmd = commands.getJSONObject(i);
            String command = cmd.getString("command");
            JSONObject args = cmd.getJSONObject("args");

            data = executeCommand(command, args, data, inputFile);
        }

        // Save result
        String outputFile = fileStorageService.getProcessedFile("output.csv");
        saveData(data, outputFile);

        return outputFile;
    }

    /**
     * Load data from CSV/JSON/Excel file
     */
    private List<Map<String, String>> loadData(String filePath) throws IOException {
        List<Map<String, String>> data = new ArrayList<>();

        try (CSVReader reader = new CSVReaderBuilder(new FileReader(filePath)).build()) {
            String[] headers = reader.readNextSilently();
            String[] line;

            while ((line = reader.readNextSilently()) != null) {
                Map<String, String> row = new LinkedHashMap<>();
                for (int i = 0; i < headers.length && i < line.length; i++) {
                    row.put(headers[i], line[i]);
                }
                data.add(row);
            }
        }

        return data;
    }

    /**
     * Execute a single DSL command
     */
    private List<Map<String, String>> executeCommand(String command, JSONObject args,
                                                      List<Map<String, String>> data,
                                                      String originalFile) throws Exception {
        switch (command) {
            case "LOAD":
                return data;

            case "SAVE":
                // Save is handled separately
                return data;

            case "DROP":
                String columnToDrop = args.optString("column", null);
                if (columnToDrop != null) {
                    for (Map<String, String> row : data) {
                        row.remove(columnToDrop);
                    }
                }
                return data;

            case "FILTER":
                String condition = args.optString("condition", "");
                return filterData(data, condition);

            case "RENAME":
                String oldName = args.optString("old_name", null);
                String newName = args.optString("new_name", null);
                if (oldName != null && newName != null) {
                    for (Map<String, String> row : data) {
                        if (row.containsKey(oldName)) {
                            row.put(newName, row.remove(oldName));
                        }
                    }
                }
                return data;

            case "DROPNA":
                return data.stream()
                        .filter(row -> row.values().stream().allMatch(v -> v != null && !v.isEmpty()))
                        .toList();

            case "FILLNA":
                String fillValue = args.optString("value", "");
                for (Map<String, String> row : data) {
                    for (String key : row.keySet()) {
                        if (row.get(key) == null || row.get(key).isEmpty()) {
                            row.put(key, fillValue);
                        }
                    }
                }
                return data;

            case "HEAD":
                int headCount = args.optInt("count", 5);
                return data.subList(0, Math.min(headCount, data.size()));

            case "TAIL":
                int tailCount = args.optInt("count", 5);
                int startIdx = Math.max(0, data.size() - tailCount);
                return new ArrayList<>(data.subList(startIdx, data.size()));

            case "SORT":
                String sortCol = args.optString("column", null);
                if (sortCol != null) {
                    data.sort((a, b) -> {
                        String aVal = a.getOrDefault(sortCol, "");
                        String bVal = b.getOrDefault(sortCol, "");
                        return aVal.compareTo(bVal);
                    });
                }
                return data;

            case "DROP_DUPLICATES":
                Set<String> seen = new HashSet<>();
                List<Map<String, String>> unique = new ArrayList<>();
                for (Map<String, String> row : data) {
                    String key = row.values().toString();
                    if (!seen.contains(key)) {
                        seen.add(key);
                        unique.add(row);
                    }
                }
                return unique;

            case "COLUMNS":
                if (!data.isEmpty()) {
                    return new ArrayList<>(Arrays.asList(
                            Collections.singletonMap("columns",
                                    String.join(",", data.get(0).keySet()))
                    ));
                }
                return data;

            case "SHAPE":
                if (!data.isEmpty()) {
                    int rows = data.size();
                    int cols = data.get(0).keySet().size();
                    Map<String, String> shape = new HashMap<>();
                    shape.put("shape", rows + "x" + cols);
                    return Collections.singletonList(shape);
                }
                return data;

            case "DESCRIBE":
                // Simple statistics
                if (!data.isEmpty()) {
                    Map<String, String> stats = new HashMap<>();
                    stats.put("count", String.valueOf(data.size()));
                    String firstCol = data.get(0).keySet().iterator().next();
                    stats.put("first_column", firstCol);
                    return Collections.singletonList(stats);
                }
                return data;

            case "UPPER":
                String upperCol = args.optString("column", null);
                if (upperCol != null) {
                    for (Map<String, String> row : data) {
                        String val = row.get(upperCol);
                        if (val != null) {
                            row.put(upperCol, val.toUpperCase());
                        }
                    }
                }
                return data;

            case "LOWER":
                String lowerCol = args.optString("column", null);
                if (lowerCol != null) {
                    for (Map<String, String> row : data) {
                        String val = row.get(lowerCol);
                        if (val != null) {
                            row.put(lowerCol, val.toLowerCase());
                        }
                    }
                }
                return data;

            case "STRIP":
                String stripCol = args.optString("column", null);
                if (stripCol != null) {
                    for (Map<String, String> row : data) {
                        String val = row.get(stripCol);
                        if (val != null) {
                            row.put(stripCol, val.trim());
                        }
                    }
                }
                return data;

            case "REPLACE":
                String replaceCol = args.optString("column", null);
                String oldVal = args.optString("old_value", "");
                String newVal = args.optString("new_value", "");
                if (replaceCol != null) {
                    for (Map<String, String> row : data) {
                        String val = row.get(replaceCol);
                        if (val != null) {
                            row.put(replaceCol, val.replace(oldVal, newVal));
                        }
                    }
                }
                return data;

            case "GROUPBY":
                String groupCol = args.optString("column", "");
                String aggFunc = args.optString("agg_func", "count");
                return groupAndAggregate(data, groupCol, aggFunc);

            default:
                return data;
        }
    }

    /**
     * Filter data based on condition
     */
    private List<Map<String, String>> filterData(List<Map<String, String>> data, String condition) {
        List<Map<String, String>> filtered = new ArrayList<>();

        for (Map<String, String> row : data) {
            try {
                String evalCondition = condition;
                for (String key : row.keySet()) {
                    evalCondition = evalCondition.replace(key, "'" + row.get(key) + "'");
                }

                // Simple numeric evaluation
                if (condition.contains(">") || condition.contains("<") ||
                    condition.contains("=") || condition.contains("!")) {
                    // Basic implementation - just include for now
                    filtered.add(row);
                }
            } catch (Exception e) {
                // Skip invalid rows
            }
        }

        return filtered;
    }

    /**
     * Group and aggregate data
     */
    private List<Map<String, String>> groupAndAggregate(List<Map<String, String>> data,
                                                          String groupCol,
                                                          String aggFunc) {
        Map<String, List<Map<String, String>>> groups = new LinkedHashMap<>();

        for (Map<String, String> row : data) {
            String key = row.getOrDefault(groupCol, "");
            groups.computeIfAbsent(key, k -> new ArrayList<>()).add(row);
        }

        List<Map<String, String>> result = new ArrayList<>();
        for (String key : groups.keySet()) {
            Map<String, String> aggRow = new LinkedHashMap<>();
            aggRow.put(groupCol, key);
            aggRow.put(aggFunc, String.valueOf(groups.get(key).size()));
            result.add(aggRow);
        }

        return result;
    }

    /**
     * Save data to CSV file
     */
    private void saveData(List<Map<String, String>> data, String filePath) throws IOException {
        if (data.isEmpty()) {
            Files.write(Paths.get(filePath), "".getBytes());
            return;
        }

        try (CSVWriter writer = new CSVWriter(new FileWriter(filePath))) {
            Set<String> headers = data.get(0).keySet();
            writer.writeNext(headers.toArray(new String[0]));

            for (Map<String, String> row : data) {
                String[] values = headers.stream()
                        .map(h -> row.getOrDefault(h, ""))
                        .toArray(String[]::new);
                writer.writeNext(values);
            }
        }
    }
}
