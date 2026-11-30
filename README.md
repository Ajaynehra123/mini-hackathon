# Campus Lost and Found Management System

A console program in C that helps students report, search and match lost and found items on campus.

Made by **Team Byte Me** for a Semester 1 class hackathon.

**Team members:** Shubh Agarwal, Ganesh Uniyal, Ajay Nehra

## The problem

On campus, lost items are posted on WhatsApp groups and notice boards. Nothing is saved, old posts get buried, and nobody connects the person who lost an item with the person who found it.

## What it does

| Menu option | What happens |
|---|---|
| 1. Report LOST item | Saves the item name, place, date and your contact |
| 2. Report FOUND item | Same details for an item someone found |
| 3. View all items | Lists every record with its status (OPEN or RETURNED) |
| 4. Search | Finds records by keyword in the item name or place, ignoring letter case |
| 5. Find matches | Pairs open lost items with open found items that have similar names |
| 6. Mark item returned | Closes a record by its ID |
| 0. Exit | Quits the program |

Records are saved in a file called `lostfound.dat`, so they are still there the next time you run the program.

## Sample run

![Program running in the terminal](screenshot.png)

In this run, a found item "Smartphone" is reported from 9th Block. Searching for "phone" returns it, because the search looks for the keyword inside the item name.

## How to run

You need a C compiler such as GCC.

```
gcc lost_and_found.c -o lost_and_found
./lost_and_found
```

On Windows PowerShell, run the program with `.\lost_and_found` instead.

## How it works

1. Each item is stored in a `struct` with an ID, type (lost or found), name, place, date, contact and a returned flag.
2. All items live in an array of up to 200 structs.
3. After every change, the whole array is written to `lostfound.dat` with `fwrite`. On start-up, `fread` loads it back.
4. Search and matching use a case-insensitive "contains" check built from `tolower` and `strstr`.
5. Input is read with `fgets` so that spaces in names like "blue water bottle" work.

## C concepts used

- Structures and arrays of structures
- File handling with binary read and write
- String functions: `strstr`, `tolower`, `strcspn`
- Functions, loops and `switch`

## Limitations

- Matching compares item names only. "Blue bottle" will not match "water bottle", so use the same key word in both reports.
- Maximum 200 records.
- No login. Anyone can mark an item as returned.
- Records cannot be deleted.

## Future improvements

- Staff login
- Email alerts when a match is found
- Photo of the item
- A database instead of a file

## Files

- `lost_and_found.c`: the full source code
- `screenshot.png`: sample run shown above
