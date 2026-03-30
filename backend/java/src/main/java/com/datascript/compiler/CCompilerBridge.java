package com.datascript.compiler;

import org.json.JSONArray;
import org.json.JSONObject;

public class CCompilerBridge {
    static {
        try {
            String osName = System.getProperty("os.name").toLowerCase();
            String libName = "dsl_compiler";
            String libPath = System.getProperty("java.library.path");

            if (osName.contains("win")) {
                System.loadLibrary(libName);
            } else if (osName.contains("mac")) {
                System.loadLibrary(libName);
            } else {
                System.loadLibrary(libName);
            }
        } catch (UnsatisfiedLinkError e) {
            System.err.println("Failed to load C library: " + e.getMessage());
            System.err.println("Make sure to compile the C code first: cd backend/c && cmake . && make");
        }
    }

    /**
     * Native method to tokenize DSL input
     */
    public native String tokenize(String input);

    /**
     * Native method to parse tokens into commands
     */
    public native String parse(String input);

    /**
     * Tokenize and return as JSONArray
     */
    public JSONArray tokenizeAsJson(String input) {
        String jsonStr = tokenize(input);
        return new JSONArray(jsonStr);
    }

    /**
     * Parse and return as JSONArray
     */
    public JSONArray parseAsJson(String input) {
        String jsonStr = parse(input);
        return new JSONArray(jsonStr);
    }
}
