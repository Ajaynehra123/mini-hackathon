/*
 * Campus Lost and Found Management System
 * Plain C, no libraries beyond the standard ones.
 * Data is saved in lostfound.dat so it survives restarts.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 200
#define DATA_FILE "lostfound.dat"

typedef struct {
    int id;
    char type;          /* 'L' = lost, 'F' = found */
    char name[40];      /* what the item is, e.g. "blue water bottle" */
    char place[40];     /* where it was lost or found */
    char date[12];      /* DD-MM-YYYY */
    char contact[30];   /* phone or email of the reporter */
    int claimed;        /* 0 = open, 1 = returned to owner */
} Item;

Item items[MAX];
int count = 0;

/* Read one line safely and strip the newline. */
void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt) {
    char line[20];
    int n = -1;
    readLine(prompt, line, sizeof line);
    sscanf(line, "%d", &n);
    return n;
}

/* Case-insensitive "does text contain word". */
int containsIgnoreCase(const char *text, const char *word) {
    char a[40], b[40];
    int i;
    for (i = 0; text[i] && i < 39; i++) a[i] = tolower((unsigned char)text[i]);
    a[i] = '\0';
    for (i = 0; word[i] && i < 39; i++) b[i] = tolower((unsigned char)word[i]);
    b[i] = '\0';
    return b[0] != '\0' && strstr(a, b) != NULL;
}

void save(void) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) { printf("Could not save data.\n"); return; }
    fwrite(&count, sizeof count, 1, f);
    fwrite(items, sizeof(Item), count, f);
    fclose(f);
}

void load(void) {
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) return;   /* first run: no file yet */
    if (fread(&count, sizeof count, 1, f) != 1 || count < 0 || count > MAX) count = 0;
    else if (fread(items, sizeof(Item), count, f) != (size_t)count) count = 0;
    fclose(f);
}

void printItem(const Item *it) {
    printf("#%d [%s] %-20s | %-15s | %s | %s | %s\n",
           it->id, it->type == 'L' ? "LOST " : "FOUND",
           it->name, it->place, it->date, it->contact,
           it->claimed ? "RETURNED" : "OPEN");
}

void addItem(char type) {
    if (count >= MAX) { printf("Database full.\n"); return; }
    Item *it = &items[count];
    it->id = count + 1;
    it->type = type;
    it->claimed = 0;
    readLine("Item name: ", it->name, sizeof it->name);
    readLine("Place: ", it->place, sizeof it->place);
    readLine("Date (DD-MM-YYYY): ", it->date, sizeof it->date);
    readLine("Your contact (phone/email): ", it->contact, sizeof it->contact);
    if (it->name[0] == '\0') { printf("Item name cannot be empty.\n"); return; }
    count++;
    save();
    printf("Saved with ID %d.\n", it->id);
}

void showAll(void) {
    if (count == 0) { printf("No records yet.\n"); return; }
    for (int i = 0; i < count; i++) printItem(&items[i]);
}

void searchItems(void) {
    char word[40];
    int hits = 0;
    readLine("Search keyword: ", word, sizeof word);
    for (int i = 0; i < count; i++) {
        if (containsIgnoreCase(items[i].name, word) ||
            containsIgnoreCase(items[i].place, word)) {
            printItem(&items[i]);
            hits++;
        }
    }
    if (!hits) printf("Nothing found.\n");
}

/* Pair every open LOST item with open FOUND items of a similar name. */
void findMatches(void) {
    int hits = 0;
    for (int i = 0; i < count; i++) {
        if (items[i].type != 'L' || items[i].claimed) continue;
        for (int j = 0; j < count; j++) {
            if (items[j].type != 'F' || items[j].claimed) continue;
            if (containsIgnoreCase(items[i].name, items[j].name) ||
                containsIgnoreCase(items[j].name, items[i].name)) {
                printf("Possible match:\n  ");
                printItem(&items[i]);
                printf("  ");
                printItem(&items[j]);
                hits++;
            }
        }
    }
    if (!hits) printf("No matches yet.\n");
}

void markReturned(void) {
    int id = readInt("Enter item ID to mark returned: ");
    if (id < 1 || id > count) { printf("Invalid ID.\n"); return; }
    items[id - 1].claimed = 1;
    save();
    printf("Item #%d marked as returned.\n", id);
}

int main(void) {
    int choice;
    load();
    do {
        printf("\n=== CAMPUS LOST & FOUND ===\n"
               "1. Report LOST item\n"
               "2. Report FOUND item\n"
               "3. View all items\n"
               "4. Search\n"
               "5. Find matches\n"
               "6. Mark item returned\n"
               "0. Exit\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: addItem('L'); break;
            case 2: addItem('F'); break;
            case 3: showAll(); break;
            case 4: searchItems(); break;
            case 5: findMatches(); break;
            case 6: markReturned(); break;
            case 0: printf("Bye.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
