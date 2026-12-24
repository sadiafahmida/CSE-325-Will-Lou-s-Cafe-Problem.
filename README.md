# Will & Lou's Cafe Problem — Operating Systems Project

A C-based concurrency simulation for **CSE325: Operating Systems** (East West University, Spring 2026). Multiple customer threads compete for a limited number of cafe tables and a shared collection of books.

## Concepts demonstrated

- **POSIX threads (`pthread`)**: each customer runs as an independent thread.
- **Counting semaphore (`sem_t`)**: limits the number of customers inside the cafe to the number of available tables. Customers wait when all tables are occupied.
- **Mutex lock (`pthread_mutex_t`)**: protects the shared book inventory while a customer checks out or returns a book, preventing race conditions.
- **Thread coordination**: the main thread waits for customer threads using `pthread_join`.

## Project flow

1. Read the number of customers, tables, and books.
2. Mark all books as available and initialize the table semaphore.
3. Create one thread per customer.
4. Each customer waits for a table, enters, and tries to borrow one available book under the mutex.
5. The customer simulates reading for two seconds, returns the book under the mutex, and releases the table semaphore.
6. The main thread joins all customer threads and cleans up synchronization objects.

## Requirements

- GCC or Clang
- POSIX-compatible environment (Linux, macOS, or WSL)
- POSIX threads and semaphores

> Native Windows Command Prompt does not provide POSIX `pthread`/`sem_t` by default. On Windows, use WSL (Ubuntu) or a Linux environment.

## Compile and run

```bash
make
./cafe
```

Or compile directly:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 -pthread src/cafe.c -o cafe
./cafe
```

Enter whole numbers from 0 to 100 when prompted. At least one table is required if the customer count is greater than zero. The reading delay is two seconds per customer, matching the project report.

## Example test scenarios

| Scenario | Customers | Tables | Books | Expected behavior |
|---|---:|---:|---:|---|
| More customers than tables | 5 | 2 | 5 | Only two customers can occupy tables at once; others wait. |
| No books available | 3 | 2 | 0 | Customers enter but report that no books are available. |
| More customers than books | 5 | 3 | 2 | Customers borrow books when available; inventory is safely reused after returns. |
| Equal inputs | 3 | 3 | 3 | All customers can enter immediately; book access remains mutex-protected. |
| No customers | 0 | 0 | 0 | Program initializes and exits cleanly. |

## Repository structure

```text
Will-Lous-Cafe-Problem/
├── src/
│   └── cafe.c
├── docs/
│   ├── PROJECT_NOTES.md
│   └── original-project-report.pdf
├── .gitignore
├── Makefile
└── README.md
```

## Academic source

The `docs/original-project-report.pdf` file is the supplied 17-page project report. The implementation in `src/cafe.c` follows its described design while adding input validation and clearer cleanup/error handling. Review team details and course metadata before making the repository public.
