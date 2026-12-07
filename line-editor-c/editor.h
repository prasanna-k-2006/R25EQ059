#ifndef EDITOR_H
#define EDITOR_H

#define INITIAL_CAPACITY 8
#define MAX_INPUT_LEN 1024

typedef struct {
    int available;
    char** lines;
    int count;
} UndoState;

typedef struct {
    char** lines;
    int count;
    int capacity;
    UndoState undo;
} Document;

void initDocument(Document* doc);
void freeDocument(Document* doc);
int ensureCapacity(Document* doc, int needed);
char* duplicateString(const char* src);
int insertLine(Document* doc, int lineNum, const char* text);
int deleteLine(Document* doc, int lineNum);
int editLine(Document* doc, int lineNum, const char* text);
void printDocument(const Document* doc);
int saveDocument(const Document* doc, const char* filename);
int loadDocument(Document* doc, const char* filename);
void searchLines(const Document* doc, const char* query);
int replaceInLine(Document* doc, int lineNum, const char* oldStr, const char* newStr);
int replaceAll(Document* doc, const char* oldStr, const char* newStr);
void printCounts(const Document* doc);
int undoLast(Document* doc);
void printHelp(void);
void processCommand(Document* doc, char* input, int* running);

#endif
