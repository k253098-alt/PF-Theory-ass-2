#include <stdio.h>

#define ROWS 3
#define COLS 3

#define POWER_BIT       0  
#define OVERLOAD_BIT    1  
#define MAINTENANCE_BIT 2  
void updateSectorStatus(int grid[ROWS][COLS]);
void querySectorStatus(int grid[ROWS][COLS]);
void runSystemDiagnostic(int grid[ROWS][COLS]);
void displayMenu();
void printStatusReport(int value);

int main() {
    int grid[ROWS][COLS] = {0}; 
    int choice;

    printf("===== IESCO Power Grid Monitoring System =====\n");

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSectorStatus(grid);
                break;
            case 2:
                querySectorStatus(grid);
                break;
            case 3:
                runSystemDiagnostic(grid);
                break;
            case 4:
                printf("Exiting system... Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void displayMenu() {
    printf("\n========= Main Menu =========\n");
    printf("1. Update Sector Status\n");
    printf("2. Query Sector Status\n");
    printf("3. Run System Diagnostic\n");
    printf("4. Exit\n");
    printf("=============================\n");
}

void updateSectorStatus(int grid[ROWS][COLS]) {
    int row, col, flag, action;

    printf("Enter sector coordinates (row [0-%d], col [0-%d]): ", ROWS - 1, COLS - 1);
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates!\n");
        return;
    }

    printf("Select status flag to update:\n");
    printf("0 - Power Status (ON/OFF)\n");
    printf("1 - Overload Warning\n");
    printf("2 - Maintenance Required\n");
    printf("Enter flag number: ");
    scanf("%d", &flag);

    if (flag < 0 || flag > 2) {
        printf("Invalid flag!\n");
        return;
    }

    printf("Enter action (1 = Set, 0 = Clear): ");
    scanf("%d", &action);

    if (action == 1) {
        grid[row][col] |= (1 << flag);  
    } else if (action == 0) {
        grid[row][col] &= ~(1 << flag); 
    } else {
        printf("Invalid action!\n");
        return;
    }

    printf("Sector [%d][%d] updated successfully.\n", row, col);
}

void querySectorStatus(int grid[ROWS][COLS]) {
    int row, col;

    printf("Enter sector coordinates (row [0-%d], col [0-%d]): ", ROWS - 1, COLS - 1);
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates!\n");
        return;
    }

    int value = grid[row][col];
    printf("\nSector [%d][%d] Status (Binary: %03b = %d):\n", row, col, value, value);
    printStatusReport(value);
}

void runSystemDiagnostic(int grid[ROWS][COLS]) {
    int overloadedCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & (1 << OVERLOAD_BIT))
                overloadedCount++;
            if (grid[i][j] & (1 << MAINTENANCE_BIT))
                maintenanceCount++;
        }
    }

    printf("\n===== System Diagnostic Report =====\n");
    printf("Total Sectors: %d\n", ROWS * COLS);
    printf("Overloaded Sectors: %d\n", overloadedCount);
    printf("Sectors Requiring Maintenance: %d\n", maintenanceCount);
    printf("====================================\n");
}


void printStatusReport(int value) {
    printf("Power Status: %s\n", (value & (1 << POWER_BIT)) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (value & (1 << OVERLOAD_BIT)) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (value & (1 << MAINTENANCE_BIT)) ? "YES" : "NO");
}
