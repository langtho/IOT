#ifndef LITTLEFS_UTILS_H
#define LITTLEFS_UTILS_H
#include "FS.h"
#include <LittleFS.h> // Utilisation de LittleFS, le remplaçant de SPIFFS

// Définir cette option à 'true' permet de formater LittleFS si le montage échoue (utilité lors du premier usage)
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
  // Affichage du contenu du fichier
  while(file.available()){
    Serial.write(file.read());
  }
  Serial.println("\n------------------------------------");
  file.close();
}

void initLittleFS() {
    Serial.println("\n--- Démarrage LittleFS ---");
    // L'option FORMAT_LITTLEFS_IF_FAILED est essentielle pour le premier usage.
    if(!LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED)){
        Serial.println( "LittleFS Mount Failed. Arrêt.");
        while(true); // Arrête le programme si le montage échoue
    } else {
        Serial.println(" LittleFS Mounted Successfully.");
        Serial.printf("Taille Totale: %u, Taille Utilisée: %u\n", LittleFS.totalBytes(), LittleFS.usedBytes());
    }
}

// -------------------------------------------------------------------------
#endif

