#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define READING_SECONDS 2

typedef struct {
    int id;
} Customer;

static sem_t available_tables;
static pthread_mutex_t book_mutex = PTHREAD_MUTEX_INITIALIZER;
static int books[MAX_ITEMS];
static int customer_count;
static int table_count;
static int book_count;

static void *customer(void *argument) {
    const Customer *customer_data = (const Customer *)argument;
    const int id = customer_data->id;
    int borrowed_book = -1;

    printf("Customer %d is waiting outside the cafe.\n", id);
    if (sem_wait(&available_tables) != 0) {
        perror("sem_wait");
        return NULL;
    }

    printf("Customer %d entered the cafe and got a table.\n", id);

    /* The book inventory is shared: protect check-and-borrow as one operation. */
    pthread_mutex_lock(&book_mutex);
    for (int i = 0; i < book_count; ++i) {
        if (books[i] == 1) {
            books[i] = 0;
            borrowed_book = i;
            break;
        }
    }
    if (borrowed_book >= 0) {
        printf("Customer %d borrowed Book %d.\n", id, borrowed_book + 1);
    } else {
        printf("Customer %d found no available books.\n", id);
    }
    pthread_mutex_unlock(&book_mutex);

    sleep(READING_SECONDS);

    if (borrowed_book >= 0) {
        pthread_mutex_lock(&book_mutex);
        books[borrowed_book] = 1;
        printf("Customer %d returned Book %d.\n", id, borrowed_book + 1);
        pthread_mutex_unlock(&book_mutex);
    }

    printf("Customer %d is leaving the cafe.\n", id);
    if (sem_post(&available_tables) != 0) {
        perror("sem_post");
    }
    return NULL;
}

static int read_count(const char *prompt, int *value) {
    char line[128];
    char *end = NULL;
    long parsed;

    printf("%s", prompt);
    if (fgets(line, sizeof line, stdin) == NULL) return 0;
    errno = 0;
    parsed = strtol(line, &end, 10);
    if (errno != 0 || end == line || parsed < 0 || parsed > MAX_ITEMS) return 0;
    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') ++end;
    if (*end != '\0') return 0;
    *value = (int)parsed;
    return 1;
}

int main(void) {
    pthread_t threads[MAX_ITEMS];
    Customer customers[MAX_ITEMS];
    int created = 0;

    puts("=== Will & Lou's Cafe: Concurrency Simulation ===");
    if (!read_count("Enter number of customers (0-100): ", &customer_count) ||
        !read_count("Enter number of tables (0-100): ", &table_count) ||
        !read_count("Enter number of books (0-100): ", &book_count)) {
        fprintf(stderr, "Invalid input. Please enter whole numbers from 0 to 100.\n");
        return EXIT_FAILURE;
    }
    if (customer_count > 0 && table_count == 0) {
        fprintf(stderr, "At least one table is required when customers are present.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < book_count; ++i) books[i] = 1;

    if (sem_init(&available_tables, 0, (unsigned int)table_count) != 0) {
        perror("sem_init");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < customer_count; ++i) {
        customers[i].id = i + 1;
        int error = pthread_create(&threads[i], NULL, customer, &customers[i]);
        if (error != 0) {
            fprintf(stderr, "Could not create customer thread %d (error %d).\n", i + 1, error);
            break;
        }
        ++created;
    }

    for (int i = 0; i < created; ++i) {
        int error = pthread_join(threads[i], NULL);
        if (error != 0) fprintf(stderr, "Could not join customer thread %d (error %d).\n", i + 1, error);
    }

    sem_destroy(&available_tables);
    pthread_mutex_destroy(&book_mutex);

    printf("\nSimulation finished. Customers completed: %d/%d.\n", created, customer_count);
    return created == customer_count ? EXIT_SUCCESS : EXIT_FAILURE;
}
