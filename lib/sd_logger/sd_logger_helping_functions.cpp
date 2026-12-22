#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include "sd_logger_helping_functions.h"

// Creates /my_project if missing
bool ensureDirectory(const char* dirPath) {
  if (!SD.exists(dirPath)) {
    if (!SD.mkdir(dirPath)){
      return false;
    };
    return true;
  }
  return true;
}

// Creates an empty CSV file only if it doesn't already exist
bool initEmptyCSV(const char* path) {
  if (!SD.exists(path)) {
    File file = SD.open(path, FILE_WRITE);
    if (file) {
      file.close(); // 0-byte empty file
    } else {
      Serial.printf("Failed to create %s\n", path);
      return false;
    }
  }

  return true;
}

// Appends one line to the target CSV file
bool appendCSVLine(const char* path, const char* dataRow) {
  File file = SD.open(path, FILE_APPEND);
  
  if (file) {
    file.println(dataRow);
    file.close();
    return true;
  } else {
    Serial.printf("Failed to append to %s\n", path);
    return false;
  }
}
