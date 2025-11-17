#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>   // for Sleep(), system("cls"), etc.
#include <direct.h>    // for _getcwd()

// Log file
#define LOG_FILE "log.txt"

unsigned char XOR_KEY;   // dynamic key from user

// Function to log actions
void logAction(const char *action) {
    FILE *log = fopen(LOG_FILE, "a");
    if (log == NULL) {
        printf("Error opening log file!\n");
        return;
    }
    time_t t = time(NULL);
    fprintf(log, "[%s] %s\n", ctime(&t), action);
    fclose(log);
}

// XOR Encrypt/Decrypt
void xorEncryptDecrypt(char *data) {
    for (int i = 0; data[i] != '\0'; i++) {
        data[i] ^= XOR_KEY;
    }
}

// 1. Create File
void createFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error creating file!\n");
        return;
    }
    printf("File '%s' created successfully.\n", filename);
    fclose(fp);
    logAction("Created file");
}

// 2. Write to File (Encrypted)
void writeFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    char data[256];
    printf("Enter text to write: ");
    getchar(); // clear newline
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = '\0';

    xorEncryptDecrypt(data);
    fprintf(fp, "%s", data);
    fclose(fp);
    printf("Data written (encrypted).\n");
    logAction("Wrote to file (encrypted)");
}

// 3. Read File (Decrypted)
void readFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    char buffer[256];
    fgets(buffer, sizeof(buffer), fp);
    fclose(fp);

    xorEncryptDecrypt(buffer);
    printf("Decrypted Content: %s\n", buffer);
    logAction("Read file (decrypted)");
}

// 4. Delete File
void deleteFile(const char *filename) {
    if (remove(filename) == 0) {
        printf("File deleted successfully.\n");
        logAction("Deleted file");
    } else {
        printf("Error deleting file!\n");
    }
}

// 5. Edit File (Decrypt → Modify → Encrypt)
void editFile(const char *filename) {
    FILE *fp = fopen(filename, "r+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    char buffer[256];
    fgets(buffer, sizeof(buffer), fp);
    fclose(fp);

    xorEncryptDecrypt(buffer);
    printf("Current content: %s\n", buffer);

    printf("Enter new content: ");
    char newData[256];
    getchar();
    fgets(newData, sizeof(newData), stdin);
    newData[strcspn(newData, "\n")] = '\0';

    xorEncryptDecrypt(newData);

    fp = fopen(filename, "w");
    fprintf(fp, "%s", newData);
    fclose(fp);

    printf("File updated successfully.\n");
    logAction("Edited file");
}

// 6. Rename File
void renameFile(const char *oldname, const char *newname) {
    if (rename(oldname, newname) == 0) {
        printf("File renamed successfully.\n");
        logAction("Renamed file");
    } else {
        printf("Error renaming file!\n");
    }
}

// 7. Display File Size
void displayFileSize(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);

    printf("File size: %ld bytes\n", size);
    logAction("Displayed file size");
}

// 8. Copy File
void copyFile(const char *source, const char *dest) {
    FILE *src = fopen(source, "r");
    if (!src) {
        printf("Source file not found!\n");
        return;
    }
    FILE *dst = fopen(dest, "w");
    if (!dst) {
        printf("Error creating destination file!\n");
        fclose(src);
        return;
    }

    char ch;
    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dst);
    }
    fclose(src);
    fclose(dst);
    printf("File copied successfully.\n");
    logAction("Copied file");
}

// 9. Display User Info (Windows-compatible)
void displayUserInfo() {
    char *user = getenv("USERNAME");
    if (user) {
        printf("Logged in as: %s\n", user);
        logAction("Displayed user info");
    } else {
        printf("Could not get username.\n");
    }
}

// 10. Display Current Directory
void displayCurrentDir() {
    char cwd[256];
    if (_getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("Current Directory: %s\n", cwd);
        logAction("Displayed current directory");
    } else {
        perror("getcwd");
    }
}

// Main Menu
int main() {
    int choice;
    char filename[50], newname[50];

    // 🔑 Ask user for key
    printf("Enter encryption key (0-255): ");
    scanf("%hhu", &XOR_KEY);

    do {
        printf("\n====== File Manager with XOR Encryption ======\n");
        printf("1. Create File\n");
        printf("2. Write to File (Encrypted)\n");
        printf("3. Read File (Decrypted)\n");
        printf("4. Delete File\n");
        printf("5. Edit File\n");
        printf("6. Rename File\n");
        printf("7. Display File Size\n");
        printf("8. Copy File\n");
        printf("9. Display User Info\n");
        printf("10. Display Current Directory\n");
        printf("11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                scanf("%s", filename);
                createFile(filename);
                break;
            case 2:
                printf("Enter filename: ");
                scanf("%s", filename);
                writeFile(filename);
                break;
            case 3:
                printf("Enter filename: ");
                scanf("%s", filename);
                readFile(filename);
                break;
            case 4:
                printf("Enter filename: ");
                scanf("%s", filename);
                deleteFile(filename);
                break;
            case 5:
                printf("Enter filename: ");
                scanf("%s", filename);
                editFile(filename);
                break;
            case 6:
                printf("Enter old filename: ");
                scanf("%s", filename);
                printf("Enter new filename: ");
                scanf("%s", newname);
                renameFile(filename, newname);
                break;
            case 7:
                printf("Enter filename: ");
                scanf("%s", filename);
                displayFileSize(filename);
                break;
            case 8:
                printf("Enter source filename: ");
                scanf("%s", filename);
                printf("Enter destination filename: ");
                scanf("%s", newname);
                copyFile(filename, newname);
                break;
            case 9:
                displayUserInfo();
                break;
            case 10:
                displayCurrentDir();
                break;
            case 11:
                printf("Exiting...\n");
                logAction("Exited program");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 11);

    return 0;
}
