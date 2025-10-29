#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CART 50

char productNames[MAX_PRODUCTS][50];
float productPrices[MAX_PRODUCTS];
int productQuantities[MAX_PRODUCTS];
int productCount = 0;
int cartIndexes[MAX_CART];
int cartQuantities[MAX_CART];
int cartCount = 0;
char customerName[50];
char customerCNIC[20];
int customerEntered = 0;

void enterCustomerInfo();
void displayInventory();
void addItemToInventory();
void addItemToCart();
void updateInventory(int index, int quantitySold);
void displayTotalBill();
void showInvoice();

int findProductByName(char name[]);
void clearInputBuffer();

int main() {
    int choice;
    int exitFlag = 0;

    strcpy(productNames[0], "Milk"); productPrices[0] = 180; productQuantities[0] = 20;
    strcpy(productNames[1], "Bread"); productPrices[1] = 120; productQuantities[1] = 15;
    strcpy(productNames[2], "Eggs"); productPrices[2] = 20; productQuantities[2] = 50;
    productCount = 3;

    printf("===== Supermarket Inventory & Billing System =====\n");

    while (!exitFlag) {
        printf("\n=========== Main Menu ===========\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit System\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                enterCustomerInfo();
                break;
            case 2:
                displayInventory();
                break;
            case 3:
                addItemToCart();
                break;
            case 4:
                displayTotalBill();
                break;
            case 5:
                showInvoice();
                break;
            case 6:
                printf("Exiting system... Goodbye!\n");
                exitFlag = 1;
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void enterCustomerInfo() {
    printf("Enter Customer Name: ");
    fgets(customerName, 50, stdin);
    customerName[strcspn(customerName, "\n")] = '\0';

    printf("Enter CNIC Number: ");
    fgets(customerCNIC, 20, stdin);
    customerCNIC[strcspn(customerCNIC, "\n")] = '\0';

    customerEntered = 1;
    printf("Customer information recorded successfully!\n");
}

void displayInventory() {
    printf("\n--- Inventory ---\n");
    printf("%-20s %-10s %-10s\n", "Product", "Price(Rs)", "Quantity");
    printf("----------------------------------------\n");
    for (int i = 0; i < productCount; i++) {
        printf("%-20s %-10.2f %-10d\n", productNames[i], productPrices[i], productQuantities[i]);
    }
}

int findProductByName(char name[]) {
    for (int i = 0; i < productCount; i++) {
        if (strcasecmp(productNames[i], name) == 0)
            return i;
    }
    return -1;
}

void addItemToCart() {
    char itemName[50];
    int quantity;
    displayInventory();

    printf("\nEnter product name to add to cart: ");
    fgets(itemName, 50, stdin);
    itemName[strcspn(itemName, "\n")] = '\0';

    int index = findProductByName(itemName);
    if (index == -1) {
        printf("Product not found in inventory!\n");
        return;
    }

    printf("Enter quantity to buy: ");
    scanf("%d", &quantity);
    clearInputBuffer();

    if (quantity > productQuantities[index]) {
        printf("Error: Only %d items left in stock.\n", productQuantities[index]);
        return;
    }

    cartIndexes[cartCount] = index;
    cartQuantities[cartCount] = quantity;
    cartCount++;

    updateInventory(index, quantity);

    printf("Added %d x %s to cart successfully!\n", quantity, productNames[index]);
}

void updateInventory(int index, int quantitySold) {
    productQuantities[index] -= quantitySold;
}

void displayTotalBill() {
    if (cartCount == 0) {
        printf("Cart is empty! Please add items first.\n");
        return;
    }

    float total = 0;
    printf("\n--- Cart Details ---\n");
    printf("%-20s %-10s %-10s %-10s\n", "Product", "Qty", "Price", "Total");
    printf("--------------------------------------------\n");

    for (int i = 0; i < cartCount; i++) {
        int idx = cartIndexes[i];
        float lineTotal = productPrices[idx] * cartQuantities[i];
        total += lineTotal;
        printf("%-20s %-10d %-10.2f %-10.2f\n", productNames[idx], cartQuantities[i], productPrices[idx], lineTotal);
    }

    printf("--------------------------------------------\n");
    printf("Total (without discount): Rs. %.2f\n", total);

    char code[20];
    printf("Do you have a promocode? (yes/no): ");
    char ans[5];
    fgets(ans, 5, stdin);
    ans[strcspn(ans, "\n")] = '\0';

    if (strcasecmp(ans, "yes") == 0) {
        printf("Enter promocode: ");
        fgets(code, 20, stdin);
        code[strcspn(code, "\n")] = '\0';

        if (strcmp(code, "Eid2025") == 0) {
            float discount = total * 0.25;
            printf("Valid promocode applied! 25%% discount.\n");
            printf("Discounted Total: Rs. %.2f\n", total - discount);
        } else {
            printf("Invalid promocode. No discount applied.\n");
        }
    } else {
        printf("No promocode applied.\n");
    }
}

void showInvoice() {
    if (!customerEntered) {
        printf("Please enter customer details first.\n");
        return;
    }

    if (cartCount == 0) {
        printf("Cart is empty! Please add items first.\n");
        return;
    }

    float total = 0;
    printf("\n===== Supermarket Invoice =====\n");
    printf("Customer: %s\n", customerName);
    printf("CNIC: %s\n", customerCNIC);
    printf("--------------------------------------------\n");
    printf("%-20s %-10s %-10s %-10s\n", "Product", "Qty", "Price", "Total");

    for (int i = 0; i < cartCount; i++) {
        int idx = cartIndexes[i];
        float lineTotal = productPrices[idx] * cartQuantities[i];
        total += lineTotal;
        printf("%-20s %-10d %-10.2f %-10.2f\n", productNames[idx], cartQuantities[i], productPrices[idx], lineTotal);
    }

    printf("--------------------------------------------\n");
    printf("Total Bill (No Discount): Rs. %.2f\n", total);

    float discountedTotal = total * 0.75; 
    printf("Total Bill (With 25%% Eid2025 Discount): Rs. %.2f\n", discountedTotal);
    printf("============================================\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
