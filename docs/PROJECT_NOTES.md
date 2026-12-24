# Project Notes

## Source report summary

The 17-page report describes the Will & Lou's Cafe Problem for CSE325 (Operating Systems), Section 09, Spring 2026. The scenario models customers entering a cafe, occupying a limited number of tables, borrowing books from a limited shared collection, returning books, and leaving.

## Synchronization design

- A counting semaphore is initialized to the number of tables. A customer calls `sem_wait` before entering and `sem_post` after leaving.
- A mutex protects the shared `books[]` array. The check-and-mark operation is performed inside one critical section so two customers cannot borrow the same book.
- The main thread uses `pthread_join` to wait for all created customer threads before destroying synchronization objects.

## Report illustrations and test cases

The original report's flowchart is on page 5. Its result screenshots on pages 12–16 demonstrate the normal run, more customers than tables, no books available, more customers than books, and equal input counts. The README maps these scenarios to reproducible input combinations.

## Implementation safeguards added

The source report's code is a teaching example. This repository version adds bounded numeric input validation, rejects a zero-table configuration when customers exist (which would otherwise leave every customer blocked indefinitely), checks key POSIX API errors, and joins only successfully created threads. It retains the report's two-second reading simulation.

## Portability

This implementation uses POSIX APIs (`pthread` and unnamed POSIX semaphores). Run it on Linux, macOS, or WSL. It will not compile unchanged in a default Windows MSVC environment.
