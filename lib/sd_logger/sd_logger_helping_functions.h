#ifndef SD_LOGGER_HELPING_FUNCTIONS
#define SD_LOGGER_HELPING_FUNCTIONS


// Creates /my_project if missing
bool ensureDirectory(const char* dirPath);

// Creates an empty CSV file only if it doesn't already exist
bool initEmptyCSV(const char* path);

// Appends one line to the target CSV file
bool appendCSVLine(const char* path, const char* dataRow);

#endif