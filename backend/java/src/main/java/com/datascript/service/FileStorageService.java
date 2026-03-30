package com.datascript.service;

import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;
import org.springframework.web.multipart.MultipartFile;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.UUID;

@Service
public class FileStorageService {

    @Value("${file.upload-dir:backend/uploads}")
    private String uploadDir;

    @Value("${file.processed-dir:backend/processed}")
    private String processedDir;

    public FileStorageService() {
        // Create directories if they don't exist
        try {
            Files.createDirectories(Paths.get("backend/uploads"));
            Files.createDirectories(Paths.get("backend/processed"));
        } catch (IOException e) {
            throw new RuntimeException("Failed to create file directories", e);
        }
    }

    /**
     * Save uploaded file and return its path
     */
    public String saveUploadedFile(MultipartFile file) throws IOException {
        if (file.isEmpty()) {
            throw new IllegalArgumentException("File is empty");
        }

        // Validate file extension
        String originalFilename = file.getOriginalFilename();
        String fileExtension = getFileExtension(originalFilename);
        if (!isAllowedExtension(fileExtension)) {
            throw new IllegalArgumentException("File type not allowed: " + fileExtension);
        }

        // Generate unique filename
        String uniqueFilename = "input_" + UUID.randomUUID() + "." + fileExtension;
        Path filePath = Paths.get(uploadDir, uniqueFilename);

        // Save file
        Files.write(filePath, file.getBytes());

        return filePath.toString();
    }

    /**
     * Get path for processed file
     */
    public String getProcessedFile(String filename) {
        String uniqueFilename = "processed_" + UUID.randomUUID() + "_" + filename;
        return Paths.get(processedDir, uniqueFilename).toString();
    }

    /**
     * Check if file can be downloaded
     */
    public boolean fileExists(String filename) {
        // Prevent path traversal
        if (filename.contains("..") || filename.startsWith("/")) {
            return false;
        }
        Path filePath = Paths.get(processedDir, filename);
        return Files.exists(filePath);
    }

    /**
     * Get file bytes for download
     */
    public byte[] getFileBytes(String filename) throws IOException {
        if (!fileExists(filename)) {
            throw new IllegalArgumentException("File not found: " + filename);
        }
        Path filePath = Paths.get(processedDir, filename);
        return Files.readAllBytes(filePath);
    }

    /**
     * Delete uploaded file
     */
    public void deleteUploadedFile(String filePath) {
        try {
            Files.deleteIfExists(Paths.get(filePath));
        } catch (IOException e) {
            // Log error but don't fail
        }
    }

    /**
     * Get file extension
     */
    private String getFileExtension(String filename) {
        if (filename == null || !filename.contains(".")) {
            return "";
        }
        return filename.substring(filename.lastIndexOf(".") + 1).toLowerCase();
    }

    /**
     * Check if file extension is allowed
     */
    private boolean isAllowedExtension(String extension) {
        String[] allowed = {"csv", "json", "xlsx", "xls"};
        for (String ext : allowed) {
            if (ext.equals(extension)) {
                return true;
            }
        }
        return false;
    }
}
