#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "editor.h"

static void clearUndoState(UndoState* undo) {
    if (undo->lines) {
        for (int i = 0; i < undo->count; i++) {
            free(undo->lines[i]);
        }
        free(undo->lines);
    }
    undo->lines = NULL;
    undo->count = 0;
    undo->available = 0;
}

static void clearDocumentLines(Document* doc) {
    for (int i = 0; i < doc->count; i++) {
        free(doc->lines[i]);
    }
    doc->count = 0;
}

void initDocument(Document* doc) {
    doc->count = 0;
    doc->capacity = INITIAL_CAPACITY;
    doc->lines = malloc((size_t)doc->capacity * sizeof(char*));
    if (!doc->lines) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(1);
    }
    doc->undo.available = 0;
    doc->undo.lines = NULL;
    doc->undo.count = 0;
}

void freeDocument(Document* doc) {
    clearDocumentLines(doc);
    free(doc->lines);
    doc->lines = NULL;
    doc->capacity = 0;
    clearUndoState(&doc->undo);
}

int ensureCapacity(Document* doc, int needed) {
    if (needed <= doc->capacity) {
        return 1;
    }
    int newCapacity = doc->capacity;
    while (newCapacity < needed) {
        newCapacity *= 2;
    }
    char** resized = realloc(doc->lines, (size_t)newCapacity * sizeof(char*));
    if (!resized) {
        printf("Error: Out of memory while expanding document.\n");
        return 0;
    }
    doc->lines = resized;
    doc->capacity = newCapacity;
    return 1;
}

char* duplicateString(const char* src) {
    size_t len = strlen(src);
    char* copy = malloc(len + 1);
    if (!copy) {
        return NULL;
    }
    memcpy(copy, src, len + 1);
    return copy;
}

static int saveUndoSnapshot(Document* doc) {
    char** snapshot = NULL;
    if (doc->count > 0) {
        snapshot = malloc((size_t)doc->count * sizeof(char*));
        if (!snapshot) {
            return 0;
        }
        for (int i = 0; i < doc->count; i++) {
            snapshot[i] = duplicateString(doc->lines[i]);
            if (!snapshot[i]) {
                for (int j = 0; j < i; j++) {
                    free(snapshot[j]);
                }
                free(snapshot);
                return 0;
            }
        }
    }
    clearUndoState(&doc->undo);
    doc->undo.lines = snapshot;
    doc->undo.count = doc->count;
    doc->undo.available = 1;
    return 1;
}

static int appendLineRaw(Document* doc, const char* text) {
    if (!ensureCapacity(doc, doc->count + 1)) {
        return 0;
    }
    char* copy = duplicateString(text);
    if (!copy) {
        printf("Error: Memory allocation failed for line text.\n");
        return 0;
    }
    doc->lines[doc->count] = copy;
    doc->count++;
    return 1;
}

int insertLine(Document* doc, int lineNum, const char* text) {
    if (lineNum < 1 || lineNum > doc->count + 1) {
        printf("Error: Line number %d out of range (valid: 1 to %d).\n", lineNum, doc->count + 1);
        return 0;
    }
    if (!ensureCapacity(doc, doc->count + 1)) {
        return 0;
    }
    char* copy = duplicateString(text);
    if (!copy) {
        printf("Error: Memory allocation failed for line text.\n");
        return 0;
    }
    saveUndoSnapshot(doc);
    int idx = lineNum - 1;
    for (int i = doc->count; i > idx; i--) {
        doc->lines[i] = doc->lines[i - 1];
    }
    doc->lines[idx] = copy;
    doc->count++;
    return 1;
}

int deleteLine(Document* doc, int lineNum) {
    if (doc->count == 0) {
        printf("Error: Document is empty.\n");
        return 0;
    }
    if (lineNum < 1 || lineNum > doc->count) {
        printf("Error: Line number %d out of range (valid: 1 to %d).\n", lineNum, doc->count);
        return 0;
    }
    saveUndoSnapshot(doc);
    int idx = lineNum - 1;
    free(doc->lines[idx]);
    for (int i = idx; i < doc->count - 1; i++) {
        doc->lines[i] = doc->lines[i + 1];
    }
    doc->count--;
    return 1;
}

int editLine(Document* doc, int lineNum, const char* text) {
    if (doc->count == 0) {
        printf("Error: Document is empty.\n");
        return 0;
    }
    if (lineNum < 1 || lineNum > doc->count) {
        printf("Error: Line number %d out of range (valid: 1 to %d).\n", lineNum, doc->count);
        return 0;
    }
    char* copy = duplicateString(text);
    if (!copy) {
        printf("Error: Memory allocation failed for line text.\n");
        return 0;
    }
    saveUndoSnapshot(doc);
    free(doc->lines[lineNum - 1]);
    doc->lines[lineNum - 1] = copy;
    return 1;
}

void printDocument(const Document* doc) {
    if (doc->count == 0) {
        printf("(Document is empty)\n");
        return;
    }
    for (int i = 0; i < doc->count; i++) {
        printf("%3d | %s\n", i + 1, doc->lines[i]);
    }
}

static void stripNewline(char* str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

static void flushStreamLine(FILE* stream) {
    int ch;
    while ((ch = fgetc(stream)) != '\n' && ch != EOF) {
    }
}

int saveDocument(const Document* doc, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Could not open '%s' for writing.\n", filename);
        return 0;
    }
    for (int i = 0; i < doc->count; i++) {
        fprintf(fp, "%s\n", doc->lines[i]);
    }
    fclose(fp);
    printf("Saved %d line(s) to '%s'.\n", doc->count, filename);
    return 1;
}

int loadDocument(Document* doc, const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Could not open file '%s'.\n", filename);
        return 0;
    }
    clearDocumentLines(doc);
    clearUndoState(&doc->undo);
    char buffer[MAX_INPUT_LEN];
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strchr(buffer, '\n') == NULL && !feof(fp)) {
            flushStreamLine(fp);
        }
        stripNewline(buffer);
        if (!appendLineRaw(doc, buffer)) {
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    printf("Loaded %d line(s) from '%s'.\n", doc->count, filename);
    return 1;
}

void searchLines(const Document* doc, const char* query) {
    if (doc->count == 0) {
        printf("Error: Document is empty.\n");
        return;
    }
    int matches = 0;
    for (int i = 0; i < doc->count; i++) {
        if (strstr(doc->lines[i], query) != NULL) {
            printf("%3d | %s\n", i + 1, doc->lines[i]);
            matches++;
        }
    }
    if (matches == 0) {
        printf("No matches found for '%s'.\n", query);
    } else {
        printf("Found %d matching line(s).\n", matches);
    }
}

static char* buildReplacedLine(const char* src, const char* oldStr, const char* newStr, int* countOut) {
    size_t oldLen = strlen(oldStr);
    size_t newLen = strlen(newStr);
    int occurrences = 0;
    const char* scan = src;
    while ((scan = strstr(scan, oldStr)) != NULL) {
        occurrences++;
        scan += oldLen;
    }
    *countOut = occurrences;
    if (occurrences == 0) {
        return NULL;
    }
    size_t resultLen = strlen(src) + (size_t)occurrences * (newLen - oldLen);
    char* result = malloc(resultLen + 1);
    if (!result) {
        return NULL;
    }
    char* dst = result;
    const char* cur = src;
    const char* hit = NULL;
    while ((hit = strstr(cur, oldStr)) != NULL) {
        size_t prefixLen = (size_t)(hit - cur);
        memcpy(dst, cur, prefixLen);
        dst += prefixLen;
        memcpy(dst, newStr, newLen);
        dst += newLen;
        cur = hit + oldLen;
    }
    strcpy(dst, cur);
    return result;
}

int replaceInLine(Document* doc, int lineNum, const char* oldStr, const char* newStr) {
    if (doc->count == 0) {
        printf("Error: Document is empty.\n");
        return 0;
    }
    if (lineNum < 1 || lineNum > doc->count) {
        printf("Error: Line number %d out of range (valid: 1 to %d).\n", lineNum, doc->count);
        return 0;
    }
    if (oldStr[0] == '\0') {
        printf("Error: Search pattern cannot be empty.\n");
        return 0;
    }
    int count = 0;
    char* updated = buildReplacedLine(doc->lines[lineNum - 1], oldStr, newStr, &count);
    if (count == 0) {
        printf("No occurrences of '%s' on line %d.\n", oldStr, lineNum);
        return 0;
    }
    if (!updated) {
        printf("Error: Memory allocation failed during replace.\n");
        return 0;
    }
    saveUndoSnapshot(doc);
    free(doc->lines[lineNum - 1]);
    doc->lines[lineNum - 1] = updated;
    printf("Replaced %d occurrence(s) on line %d.\n", count, lineNum);
    return count;
}

int replaceAll(Document* doc, const char* oldStr, const char* newStr) {
    if (doc->count == 0) {
        printf("Error: Document is empty.\n");
        return 0;
    }
    if (oldStr[0] == '\0') {
        printf("Error: Search pattern cannot be empty.\n");
        return 0;
    }
    int total = 0;
    int snapshotSaved = 0;
    for (int i = 0; i < doc->count; i++) {
        int lineCount = 0;
        char* updated = buildReplacedLine(doc->lines[i], oldStr, newStr, &lineCount);
        if (lineCount > 0) {
            if (!updated) {
                printf("Error: Memory allocation failed during replace.\n");
                return total;
            }
            if (!snapshotSaved) {
                saveUndoSnapshot(doc);
                snapshotSaved = 1;
            }
            free(doc->lines[i]);
            doc->lines[i] = updated;
            total += lineCount;
        }
    }
    if (total == 0) {
        printf("No occurrences of '%s' found.\n", oldStr);
    } else {
        printf("Replaced %d occurrence(s) across document.\n", total);
    }
    return total;
}

void printCounts(const Document* doc) {
    int words = 0;
    for (int i = 0; i < doc->count; i++) {
        int inWord = 0;
        for (const char* p = doc->lines[i]; *p != '\0'; p++) {
            if (isspace((unsigned char)*p)) {
                inWord = 0;
            } else if (!inWord) {
                words++;
                inWord = 1;
            }
        }
    }
    printf("Lines: %d, Words: %d\n", doc->count, words);
}

int undoLast(Document* doc) {
    if (!doc->undo.available) {
        printf("Error: Nothing to undo.\n");
        return 0;
    }
    if (!ensureCapacity(doc, doc->undo.count)) {
        return 0;
    }
    clearDocumentLines(doc);
    for (int i = 0; i < doc->undo.count; i++) {
        doc->lines[i] = doc->undo.lines[i];
    }
    doc->count = doc->undo.count;
    free(doc->undo.lines);
    doc->undo.lines = NULL;
    doc->undo.count = 0;
    doc->undo.available = 0;
    printf("Undid last action.\n");
    return 1;
}

void printHelp(void) {
    printf("Commands:\n");
    printf("  i <n> <text>          Insert text at line n\n");
    printf("  d <n>                 Delete line n\n");
    printf("  e <n> <text>          Edit/replace line n\n");
    printf("  p                     Print document\n");
    printf("  s <file>              Save document to file\n");
    printf("  l <file>              Load document from file\n");
    printf("  f <word>              Search for word/phrase\n");
    printf("  r <old> <new>         Replace old with new across document\n");
    printf("  rl <n> <old> <new>    Replace old with new on line n\n");
    printf("  c                     Show line and word count\n");
    printf("  u                     Undo last insert, delete, edit, or replace\n");
    printf("  h                     Show help\n");
    printf("  q                     Quit\n");
}

static char* skipSpaces(char* str) {
    while (*str != '\0' && isspace((unsigned char)*str)) {
        str++;
    }
    return str;
}

static void trimTrailingSpaces(char* str) {
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }
}

static int parseIntToken(char** cursor, int* outValue) {
    char* start = skipSpaces(*cursor);
    if (*start == '\0') {
        return 0;
    }
    errno = 0;
    char* endPtr = NULL;
    long val = strtol(start, &endPtr, 10);
    if (errno == ERANGE || endPtr == start || (*endPtr != '\0' && !isspace((unsigned char)*endPtr))) {
        return 0;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return 0;
    }
    *outValue = (int)val;
    *cursor = endPtr;
    return 1;
}

static int parseWordToken(char** cursor, char* outBuf, int maxLen) {
    char* start = skipSpaces(*cursor);
    if (*start == '\0') {
        return 0;
    }
    int len = 0;
    while (start[len] != '\0' && !isspace((unsigned char)start[len]) && len < maxLen - 1) {
        outBuf[len] = start[len];
        len++;
    }
    if (start[len] != '\0' && !isspace((unsigned char)start[len])) {
        return 0;
    }
    outBuf[len] = '\0';
    *cursor = start + len;
    return 1;
}

void processCommand(Document* doc, char* input, int* running) {
    char* cursor = skipSpaces(input);
    if (*cursor == '\0') {
        return;
    }

    char cmd[32];
    if (!parseWordToken(&cursor, cmd, sizeof(cmd))) {
        printf("Error: Invalid command.\n");
        return;
    }

    if (strcmp(cmd, "i") == 0) {
        int lineNum = 0;
        if (!parseIntToken(&cursor, &lineNum)) {
            printf("Error: Invalid or missing line number. Usage: i <n> <text>\n");
            return;
        }
        char* text = skipSpaces(cursor);
        if (*text == '\0') {
            printf("Error: Missing line text. Usage: i <n> <text>\n");
            return;
        }
        if (insertLine(doc, lineNum, text)) {
            printf("Inserted at line %d.\n", lineNum);
        }
    } else if (strcmp(cmd, "d") == 0) {
        int lineNum = 0;
        if (!parseIntToken(&cursor, &lineNum) || *skipSpaces(cursor) != '\0') {
            printf("Error: Invalid line number. Usage: d <n>\n");
            return;
        }
        if (deleteLine(doc, lineNum)) {
            printf("Deleted line %d.\n", lineNum);
        }
    } else if (strcmp(cmd, "e") == 0) {
        int lineNum = 0;
        if (!parseIntToken(&cursor, &lineNum)) {
            printf("Error: Invalid or missing line number. Usage: e <n> <text>\n");
            return;
        }
        char* text = skipSpaces(cursor);
        if (*text == '\0') {
            printf("Error: Missing line text. Usage: e <n> <text>\n");
            return;
        }
        if (editLine(doc, lineNum, text)) {
            printf("Updated line %d.\n", lineNum);
        }
    } else if (strcmp(cmd, "p") == 0 && *skipSpaces(cursor) == '\0') {
        printDocument(doc);
    } else if (strcmp(cmd, "s") == 0) {
        char* filename = skipSpaces(cursor);
        trimTrailingSpaces(filename);
        if (*filename == '\0') {
            printf("Error: Missing filename. Usage: s <file>\n");
            return;
        }
        saveDocument(doc, filename);
    } else if (strcmp(cmd, "l") == 0) {
        char* filename = skipSpaces(cursor);
        trimTrailingSpaces(filename);
        if (*filename == '\0') {
            printf("Error: Missing filename. Usage: l <file>\n");
            return;
        }
        loadDocument(doc, filename);
    } else if (strcmp(cmd, "f") == 0) {
        char* query = skipSpaces(cursor);
        trimTrailingSpaces(query);
        if (*query == '\0') {
            printf("Error: Missing search query. Usage: f <word>\n");
            return;
        }
        searchLines(doc, query);
    } else if (strcmp(cmd, "r") == 0) {
        char oldStr[256];
        char newStr[256];
        if (!parseWordToken(&cursor, oldStr, sizeof(oldStr)) ||
            !parseWordToken(&cursor, newStr, sizeof(newStr)) ||
            *skipSpaces(cursor) != '\0') {
            printf("Error: Invalid syntax. Usage: r <old> <new>\n");
            return;
        }
        replaceAll(doc, oldStr, newStr);
    } else if (strcmp(cmd, "rl") == 0) {
        int lineNum = 0;
        char oldStr[256];
        char newStr[256];
        if (!parseIntToken(&cursor, &lineNum) ||
            !parseWordToken(&cursor, oldStr, sizeof(oldStr)) ||
            !parseWordToken(&cursor, newStr, sizeof(newStr)) ||
            *skipSpaces(cursor) != '\0') {
            printf("Error: Invalid syntax. Usage: rl <n> <old> <new>\n");
            return;
        }
        replaceInLine(doc, lineNum, oldStr, newStr);
    } else if (strcmp(cmd, "c") == 0 && *skipSpaces(cursor) == '\0') {
        printCounts(doc);
    } else if (strcmp(cmd, "u") == 0 && *skipSpaces(cursor) == '\0') {
        undoLast(doc);
    } else if (strcmp(cmd, "h") == 0 && *skipSpaces(cursor) == '\0') {
        printHelp();
    } else if (strcmp(cmd, "q") == 0 && *skipSpaces(cursor) == '\0') {
        *running = 0;
    } else {
        printf("Error: Unknown or malformed command '%s'. Type 'h' for help.\n", cmd);
    }
}

int main(int argc, char* argv[]) {
    Document doc;
    initDocument(&doc);

    if (argc >= 2) {
        loadDocument(&doc, argv[1]);
    }

    char buffer[MAX_INPUT_LEN];
    int running = 1;

    printf("Simple Line Editor (type 'h' for help)\n");
    while (running) {
        printf("> ");
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            break;
        }
        if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
            flushStreamLine(stdin);
            printf("Error: Input too long (max %d characters).\n", MAX_INPUT_LEN - 2);
            continue;
        }
        stripNewline(buffer);
        processCommand(&doc, buffer, &running);
    }

    freeDocument(&doc);
    return 0;
}
