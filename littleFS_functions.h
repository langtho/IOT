// LittleFS utilities
// Filesystem to store HTML and CSS files for the web server
// Based on examples from the ESP32 documentation

#ifndef LITTLEFS_UTILS_H
#define LITTLEFS_UTILS_H
#include "FS.h"
#include <LittleFS.h>

// Format filesystem if mount fails (useful for first time use)
#define FORMAT_LITTLEFS_IF_FAILED true

// --- Fonctions utilitaires (basées sur les exemples de la documentation) ---

/**
 * @brief Liste tous les fichiers et répertoires à la racine.
 * @param fs Le système de fichiers (LittleFS).
 * @param dirname Le chemin du répertoire à lister (doit être "/").
 */
void listDir(fs::FS &fs, const char * dirname) {
  Serial.printf("Listing directory: %s\r\n", dirname);

  File root = fs.open(dirname);
  if(!root){
    Serial.println("- failed to open directory");
    return;
  }
  if(!root.isDirectory()){
    Serial.println(" - not a directory");
    return;
  }

  // Loop through all files
  File file = root.openNextFile();
  while(file){
    if(file.isDirectory()){
      Serial.print(" DIR : ");
      Serial.println(file.name());
    } else {
      Serial.print(" FILE: ");
      Serial.print(file.name());
      Serial.print("\tSIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

/**
 * @brief Lit et affiche le contenu d'un fichier dans la console.
 * @param fs Le système de fichiers (LittleFS).
 * @param path Le chemin du fichier (ex: "/index.html").
 */
void readFile(fs::FS&fs, const char* path){
  Serial.printf("Reading file: %s\r\n", path);
  
  File file = fs.open(path);
  if(!file || file.isDirectory()){
    Serial.println("- failed to open file for reading (or not found)");
    return;
  }

  Serial.println("- read from file:");
  Serial.println("------------------------------------");
  while(file.available()){
    Serial.write(file.read());
  }
  Serial.println("\n------------------------------------");
  file.close();
}

// Initialize the filesystem
// Will format if first time (FORMAT_LITTLEFS_IF_FAILED = true)
void initLittleFS() {
    Serial.println("\n--- Starting LittleFS ---");
    if(!LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED)){
        Serial.println("LittleFS Mount Failed. Stopping.");
        while(true); // Stop here if fs fails
    } else {
        Serial.println("LittleFS Mounted Successfully.");
        Serial.printf("Total: %u bytes, Used: %u bytes\n", LittleFS.totalBytes(), LittleFS.usedBytes());
    }
}

#endif

