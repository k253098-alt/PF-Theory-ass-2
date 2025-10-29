#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100


void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void processSale(int isbns[], int quantities[], int bookCount);
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);
int findBookByISBN(int isbns[], int bookCount, int searchISBN);

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int bookCount = 0;
    int choice;

    do {
        printf("\n===== Liberty Books Inventory System =====\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, quantities, bookCount);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}


int findBookByISBN(int isbns[], int bookCount, int searchISBN) {
    for (int i = 0; i < bookCount; i++) {
        if (isbns[i] == searchISBN) {
            return i;
        }
    }
    return -1;
}


void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount) {
    if (*bookCount >= MAX_BOOKS) {
        printf("Inventory is full! Cannot add more books.\n");
        return;
    }

    int newISBN;
    printf("Enter ISBN: ");
    scanf("%d", &newISBN);
    getchar();


    if (findBookByISBN(isbns, *bookCount, newISBN) != -1) {
        printf("Error: A book with this ISBN already exists.\n");
        return;
    }

    isbns[*bookCount] = newISBN;

    printf("Enter Title: ");
    fgets(titles[*bookCount], 50, stdin);
    titles[*bookCount][strcspn(titles[*bookCount], "\n")] = '\0'; 

    printf("Enter Price: ");
    scanf("%f", &prices[*bookCount]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[*bookCount]);

    (*bookCount)++;

    printf("Book added successfully!\n");
}


void processSale(int isbns[], int quantities[], int bookCount) {
    if (bookCount == 0) {
        printf("No books available in inventory.\n");
        return;
    }

    int saleISBN, quantitySold;
    printf("Enter ISBN for sale: ");
    scanf("%d", &saleISBN);

    int index = findBookByISBN(isbns, bookCount, saleISBN);
    if (index == -1) {
        printf("Book not found!\n");
        return;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &quantitySold);

    if (quantitySold > quantities[index]) {
        printf("Error: Not enough stock. Only %d copies available.\n", quantities[index]);
    } else {
        quantities[index] -= quantitySold;
        printf("Sale processed successfully! Remaining stock: %d\n", quantities[index]);
    }
}


void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount) {
    printf("\n===== Low-Stock Report (Quantity < 5) =====\n");
    int found = 0;

    for (int i = 0; i < bookCount; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: Rs. %.2f | Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("All books are sufficiently stocked.\n");
    }
}
