#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//struct that works as node in linked list
struct Shipment {
    int bambooType;
    int amount;
    int year; 
    int month;
    int day;
    int supplierID;
    struct Shipment *next; //linked list pointer
};

//prints menu options
void printMenu(){
    printf("Menu:\n");
    printf("1. Display Bamboo Inventory\n");
    printf("2. Load Shipments from File\n");
    printf("3. Add a Shipment\n");
    printf("4. Remove a Shipment\n");
    printf("5. Search for a Shipment\n");
    printf("6. Sort Shipments\n");
    printf("7. Generate Report\n");
    printf("Press any other key to Exit\n");
    printf("Enter your choice (1-7):\n");
}

//llops throuogh linked list and prints each shipment
void printInventory(struct Shipment *head){
    if (head == NULL){
        printf("No shipments available.\n");
        return;
    }
    int i = 1;
    for (struct Shipment *current = head; current != NULL; current = current->next){
        printf("Shipment %d) - Bamboo Type: %d, Amount: %d, Date: %d-%02d-%02d, Supplier ID: %d\n", i, current->bambooType, current->amount, current->year, current->month, current->day, current->supplierID);
        i++;
    }
}
int isExpired(int shipYear, int shipMonth, int shipDay, int currentDateValue) {
    struct tm ship = {0};
    ship.tm_year = shipYear - 1900;
    ship.tm_mon = shipMonth - 1;
    ship.tm_mday = shipDay + 7;  // add 7 days to shipping date for expiry date
    mktime(&ship);         

    int expiryValue = (ship.tm_year + 1900) * 10000 + (ship.tm_mon + 1) * 100 + ship.tm_mday;

    return currentDateValue > expiryValue; // returns 1 if expired, 0 otherwise
}

//loads shipments from a file into the linked list
void loadFile(const char *filename, struct Shipment **head, struct Shipment **tail, int *length, int currentDateValue) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("ERROR. File '%s' could not be found.\n", filename);
        return;
    }

    int bambooType, amount, supplierID;
    char date[11];
    char lineBuffer[256];
    int line = 1;

    printf("Loading shipments from file: %s\n", filename);
    // Read each line from the file
    while (fgets(lineBuffer, sizeof(lineBuffer), file)) {
        
        char dateToken[32];
        //confirms the line is in the correct format
        if (sscanf(lineBuffer, "%d %d %31s %d", &bambooType, &amount, dateToken, &supplierID) != 4) {
            printf("Shipment %d not loaded: Invalid format or contents.\n", line);
            line++;
            continue; //skips to next line if not correct format
        }

        //checks the date format is correct
        int year, month, day;
        if (sscanf(dateToken, "%d-%d-%d", &year, &month, &day) != 3) {
            printf("Shipment %d not loaded: Invalid date format (%s).\n", line, dateToken);
            line++;
            continue;
        }

        //checks date values are in valid ranges
        if (month < 1 || month > 12 || day < 1 || day > 31) {
            printf("Shipment %d not loaded: Invalid day or month values (%s).\n", line, dateToken);
            line++;
            continue;
        }

        //FOR BONUS MARK, does not load expired shipments
        if (isExpired(year, month, day, currentDateValue)) {
            printf("Shipment %d not loaded: EXPIRED PRODUCT.\n", line);
            line++;
            continue;
        }

        

        
        struct Shipment *newShipment = (struct Shipment *)malloc(sizeof(struct Shipment));
        if (!newShipment) {
            printf("Memory allocation failed.\n");
            fclose(file);
            return;
        }

        newShipment->bambooType = bambooType;
        newShipment->amount = amount;
        newShipment->year = year;
        newShipment->month = month;
        newShipment->day = day;
        newShipment->supplierID = supplierID;
        newShipment->next = NULL;

        //ads to linked list
        if (*head == NULL) {
            //if list is empty
            *head = newShipment;
            *tail = newShipment;
        } else {
            //adds to end of list
            (*tail)->next = newShipment;
            *tail = newShipment;
        }

        (*length)++;
        //loaded properly
        printf("Loaded Shipment %d - Bamboo Type: %d, Amount: %d, Date: %04d-%02d-%02d, Supplier ID: %d\n",line, bambooType, amount, year, month, day, supplierID);
        //WARNING if close to expiry
        if (isExpired(year, month, day-2, currentDateValue)) {
            printf("Warning: Shipment %d is close to expiry.\n", line);
        }
        line++;
    }

    fclose(file);
}

//manual shipment addition
void addShipment(struct Shipment **head, struct Shipment **tail, int *length, int currentDateValue) {
    int bambooType;
    int amount;
    char date[11];
    int year;
    int month;
    int day;
    int supplierID;
    char inputBuffer[100];
    printf("To add a shipment, please provide the following details:\n");

    //get and verify bamboo input
    while (1) {
        printf("Bamboo Type (0-9): ");
        if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
            if (sscanf(inputBuffer, "%d", &bambooType) == 1 && bambooType >= 0 && bambooType <= 9) {
                break;
            } else {
                printf("Invalid Bamboo Type. Must be a number between 0 and 9.\n");
            }
        } else {
            printf("Input error. Please try again.\n");
        }
    }
    
    //get and verify amount input
    printf("Amount: ");
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%d", &amount) == 1 && amount > 0) {
            break;
        } else {
            printf("Invalid Amount. Must be a positive integer.\n");
        }
    }
    
    //get and verfiy date input
    printf("Date (YYYY-MM-DD): ");
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%10s", date) == 1 && date[4] == '-' && date[7] == '-') {
            year = atoi(strtok(date, "-"));
            month = atoi(strtok(NULL, "-"));
            day = atoi(strtok(NULL, "-"));
            if (year > 0 && month >= 1 && month <= 12 && day >= 1 && day <= 31) {
                break;
            } else {
                printf("Invalid Date. Please ensure the date is valid.\n");
            }
            
        } else {
            printf("Invalid Date input. Please enter in format YYYY-MM-DD.\n");
        }
    }

    //for bonus mark, will not add if expired
    if (isExpired(year, month, day, currentDateValue)) {
        printf("Cannot add shipment. The provided date indicates the shipment is expired.\n");
        return;
    }

    //warning if close to expiry
    if (isExpired(year, month, day-2, currentDateValue)) {
        printf("Warning: The provided date indicates the shipment is close to expiry.\n");
    }
    

    //get and verify supplier ID input
    printf("Supplier ID: ");
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%d", &supplierID) == 1 && supplierID > 0) {
            break;
        } else {
            printf("Invalid Supplier ID. Must be a positive integer.\n");
        }
    }

    //create new shipment node
    struct Shipment *newShipment = (struct Shipment *)malloc(sizeof(struct Shipment));
    if (newShipment == NULL){
        printf("Memory allocation failed for new shipment.\n");
        return;
    }
    newShipment->bambooType = bambooType;
    newShipment->amount = amount;
    newShipment->year = year;
    newShipment->month = month;
    newShipment->day = day;
    newShipment->supplierID = supplierID;
    newShipment->next = NULL;
    printf("Shipment added successfully: Bamboo Type: %d, Amount: %d, Date: %d-%d-%d, Supplier ID: %d\n", bambooType, amount, year, month, day, supplierID);
    if (*head == NULL){
        *head = newShipment; //if list is empty, set head to new shipment
        *tail = newShipment; //set tail to new shipment as well as the list only has one item
    } else {
        (*tail)->next = newShipment; //link the new shipment to the end of the list
        *tail = newShipment; //update the tail pointer
    }
    (*length)++;
}

//removes a shipment from the linked list based on user input
void removeShipment(struct Shipment **head, struct Shipment **tail, int *length){
    if (*head == NULL){
        printf("No shipments available to remove.\n");
        return;
    }
    
    //display current inventory
    printInventory(*head);

    int removeChoice = 0;
    char inputBuffer[100];

    //choice based on position in list
    printf("Enter the number of the shipment you want to remove (1-%d): ", *length);
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%d", &removeChoice) == 1 && removeChoice >= 1 && removeChoice <= *length) {
            break;
        } else {
            printf("Invalid choice. Please enter a number between 1 and %d: ", *length);
        }
    }
    struct Shipment *current = *head;
    struct Shipment *previous = NULL;
    for (int j = 1; j < removeChoice; j++){
        previous = current;
        current = current->next;
    }
    if (previous == NULL){
        *head = current->next; //removing the head
    } else {
        previous->next = current->next; //link previous to next, removing current from list
    }
    if (current == *tail){
        *tail = previous; //update tail if last item is removed
    }
    free(current); //deletes the removed shipment
    (*length)--;
    printf("Shipment %d removed successfully.\n", removeChoice);

}

//simple for loop search based on bambootype 
void searchByBambooType(struct Shipment **head, struct Shipment **tail, int *length){
    printf("What type of bamboo is Mochi looking for? (0-9):\n");
    int bambooType;
    char inputBuffer[100];
    //user input and verification
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%d", &bambooType) == 1 && bambooType >= 0 && bambooType <= 9) {
            break;
        } else {
            printf("Invalid Bamboo Type. Must be a number between 0 and 9.\n");
        }
    }
    
    int found = 0;
    printf("Searching for shipments with Bamboo Type: %d\n", bambooType);
    for(struct Shipment *current = *head; current != NULL; current = current->next){
        if (current->bambooType == bambooType){
            printf("Found Shipment - Bamboo Type: %d, Amount: %d, Date: %d-%02d-%02d, Supplier ID: %d\n", current->bambooType, current->amount, current->year, current->month, current->day, current->supplierID);
            found += 1;
        }
    }
    if (found == 0){
        printf("No shipments found with Bamboo Type: %d\n", bambooType);
    } else {
        printf("Total of %d shipments found with Bamboo Type: %d\n", found, bambooType);
    }
}

//same as above but for supplier ID
void searchBySupplierID(struct Shipment **head, struct Shipment **tail, int *length){
    printf("What Supplier ID is Mochi looking for?:\n");
    int supplierID;
    char inputBuffer[100];
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%d", &supplierID) == 1 && supplierID > 0) {
            break;
        } else {
            printf("Invalid Supplier ID. Must be a positive integer.\n");
        }
    }
    int found = 0;
    printf("Searching for shipments with Supplier ID: %d\n", supplierID);
    for(struct Shipment *current = *head; current != NULL; current = current->next){
        if (current->supplierID == supplierID){
            printf("Found Shipment - Bamboo Type: %d, Amount: %d, Date: %d-%02d-%02d, Supplier ID: %d\n", current->bambooType, current->amount, current->year, current->month, current->day, current->supplierID);
            found += 1;
        }
    }
    if (found == 0){
        printf("No shipments found with Supplier ID: %d\n", supplierID);
    } else {
        printf("Total of %d shipments found with Supplier ID: %d\n", found, supplierID);
    }
}

//search based on date range
void searchByDateRange(struct Shipment **head, struct Shipment **tail, int *length){
    printf("Enter the start date (YYYY-MM-DD):\n");
    char startDate[11]; 
    int startYear, startMonth, startDay;
    char inputBuffer[100];
    //get first date and verify input
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%10s", startDate) == 1 && startDate[4] == '-' && startDate[7] == '-') {
            startYear = atoi(strtok(startDate, "-"));
            startMonth = atoi(strtok(NULL, "-"));
            startDay = atoi(strtok(NULL, "-"));
            if (startYear > 0 && startMonth >= 1 && startMonth <= 12 && startDay >= 1 && startDay <= 31) {
                break;
            } else {
                printf("Invalid Date. Please ensure the date is valid.\n");
            }
            
        } else {
            printf("Invalid Date input. Please enter in format YYYY-MM-DD.\n");
        }
    }
    //get second date and verify input
    printf("Enter the end date (YYYY-MM-DD):\n");
    char endDate[11];
    int endYear, endMonth, endDay;
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%10s", endDate) == 1 && endDate[4] == '-' && endDate[7] == '-') {
            endYear = atoi(strtok(endDate, "-"));
            endMonth = atoi(strtok(NULL, "-"));
            endDay = atoi(strtok(NULL, "-"));
            if (endYear > 0 && endMonth >= 1 && endMonth <= 12 && endDay >= 1 && endDay <= 31) {
                break;
            } else {
                printf("Invalid Date. Please ensure the date is valid.\n");
            }
            
        } else {
            printf("Invalid Date input. Please enter in format YYYY-MM-DD.\n");
        }
    }
    //converts dates to comparable integers and checks if each shipment is in the range
    int found = 0;
    printf("Searching for shipments between %d-%02d-%02d and %d-%02d-%02d\n", startYear, startMonth, startDay, endYear, endMonth, endDay);
    for(struct Shipment *current = *head; current != NULL; current = current->next){
        int currentDateValue = current->year * 10000 + current->month * 100 + current->day; 
        //ex 2025-12-31 becomes 20251231 for easy greater than less than comparison
        int startDateValue = startYear * 10000 + startMonth * 100 + startDay;
        int endDateValue = endYear * 10000 + endMonth * 100 + endDay;
        if (currentDateValue >= startDateValue && currentDateValue <= endDateValue){
            printf("Found Shipment - Bamboo Type: %d, Amount: %d, Date: %d-%02d-%02d, Supplier ID: %d\n", current->bambooType, current->amount, current->year, current->month, current->day, current->supplierID);
            found += 1;
        }
    }
    if (found == 0){
        printf("No shipments found in the specified date range.\n");
    } else {
        printf("Total of %d shipments found in the specified date range.\n", found);
    }
}

//menu to choose which search method to use
void searchShipment(struct Shipment **head, struct Shipment **tail, int *length){
    printf("Do you want to search for a shipment by:\n");
    printf("1. Bamboo Type\n");
    printf("2. Supplier ID\n");
    printf("3. Date range\n");
    printf("Enter your choice (1-3):\n");
    int searchChoice = 0;
    char inputBuffer[100];
    while(fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        if (sscanf(inputBuffer, "%d", &searchChoice) == 1 && searchChoice >= 1 && searchChoice <= 3) {
            break;
        } else {
            printf("Invalid choice. Please enter a number between 1 and 3: ");
        }
    }
    switch(searchChoice){
        case 1:
            searchByBambooType(head, tail, length);
            break;
        case 2:
            searchBySupplierID(head, tail, length);
            break;
        case 3:
            searchByDateRange(head, tail, length);
            break;
    }
}

//bubblesort of lnked list baesed on amount
void sortByAmount(struct Shipment **head, struct Shipment **tail, int *length){
    if (*head == NULL || (*head)->next == NULL){
        printf("Not enough shipments to sort.\n");
        return;
    }
    int swapped;
    do { //bubblesort
        swapped = 0;
        struct Shipment *current = *head;
        struct Shipment *previous = NULL;
        while (current != NULL && current->next != NULL){
            if (current->amount > current->next->amount){
        
                struct Shipment *temp = current->next;
                current->next = temp->next;
                temp->next = current;
                if (previous == NULL){
                    *head = temp; 
                } else {
                    previous->next = temp; 
                }
                previous = temp;
                swapped = 1;
            } else {
                previous = current;
                current = current->next;
            }
        }
    } while(swapped);

    struct Shipment *current = *head;
    while (current->next != NULL){
        current = current->next;
    }
    *tail = current;
    printf("Shipments sorted by amount successfully.\n");
    printInventory(*head);
}


//bubblesort of linked list based on date
void sortByDate(struct Shipment **head, struct Shipment **tail, int *length){
    if (*head == NULL || (*head)->next == NULL){
        printf("Not enough shipments to sort.\n");
        return;
    }
    int swapped;
    do { 
        swapped = 0;
        struct Shipment *current = *head;
        struct Shipment *previous = NULL;
        while (current != NULL && current->next != NULL){
            int currentDateValue = current->year * 10000 + current->month * 100 + current->day;
            int nextDateValue = current->next->year * 10000 + current->next->month * 100 + current->next->day;
            if (currentDateValue > nextDateValue){
                
                struct Shipment *temp = current->next;
                current->next = temp->next;
                temp->next = current;
                if (previous == NULL){
                    *head = temp;
                } else {
                    previous->next = temp;
                }
                previous = temp; 
                swapped = 1;
            } else {
                previous = current;
                current = current->next;
            }
        }
    } while(swapped);
    struct Shipment *current = *head;
    while (current->next != NULL){
        current = current->next;
    }
    *tail = current;
    printf("Shipments sorted by date successfully.\n");
    printInventory(*head);
    
}
//bubblesort of linked list based on bamboo type
void sortByBambooType(struct Shipment **head, struct Shipment **tail, int *length){
    if (*head == NULL || (*head)->next == NULL){
        printf("Not enough shipments to sort.\n");
        return;
    }
    int swapped;
    do { 
        swapped = 0;
        struct Shipment *current = *head;
        struct Shipment *previous = NULL;
        while (current != NULL && current->next != NULL){
            if (current->bambooType > current->next->bambooType){
              
                struct Shipment *temp = current->next;
                current->next = temp->next;
                temp->next = current;
                if (previous == NULL){
                    *head = temp;
                } else {
                    previous->next = temp;
                }
                previous = temp;
                swapped = 1;
            } else {
                previous = current;
                current = current->next;
            }
        }
    } while(swapped);
    struct Shipment *current = *head;
    while (current->next != NULL){
        current = current->next;
    }
    *tail = current;
    printf("Shipments sorted by bamboo type successfully.\n");
    printInventory(*head);
    
}

//menu to choose which sort method to use
void sortShipment(struct Shipment **head, struct Shipment **tail, int *length){
    int sortChoice = 0;
    char inputBuffer[100];

    printf("Sort Shipments by:\n");
    printf("1. Amount\n");
    printf("2. Date\n");
    printf("3. Bamboo Type\n");
    printf("Enter your choice (1-3):\n");

    if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
        sscanf(inputBuffer, "%d", &sortChoice);
    } else {
        sortChoice = 0;
    }

    switch(sortChoice){
        case 1:
            sortByAmount(head, tail, length);
            break;
        case 2:
            sortByDate(head, tail, length);
            break;
        case 3:
            sortByBambooType(head, tail, length);
            break;
        default:
            printf("Invalid choice. Returning to main menu.\n");
            break;
    }
}

//helper to get amount of a specific bamboo type
int getQuantityOfBambooType(struct Shipment **head, int bambooType){
    int total = 0;
    for (struct Shipment *current = *head; current != NULL; current = current->next){
        if (current->bambooType == bambooType){
            total += current->amount;
        }
    }
    return total;
}

//helper to get % of bamboo from a supplier
int getPercentOfBambooFromSupplier(struct Shipment **head, int supplierID){
    int totalBamboo = 0;
    int supplierAmount = 0;
    for (struct Shipment *current = *head; current != NULL; current = current->next){
        totalBamboo += current->amount;
        if (current->supplierID == supplierID){
            supplierAmount += current->amount;
        }
    }
    if (totalBamboo == 0){
        return 0;
    }
    return (supplierAmount * 100) / totalBamboo;
}

//generates report file based on current inventory
void generateReport(struct Shipment **head){
    FILE *reportFile = fopen("report.txt", "w");
    if (reportFile == NULL){
        printf("Error creating report file.\n");
        return;
    }
    if (*head == NULL){
        fprintf(reportFile, "No shipments available to generate report.\n");
        fclose(reportFile);
        return;
    }

    fprintf(reportFile, "Mochi's Bamboo Supply Report\n\n");
    fprintf(reportFile, "Total Bamboo stock\n");

    int firstMost = 0;
    int firstMostType = -1;
    int secondMost = 0;
    int secondMostType = -1;
    int thirdMost = 0;
    int thirdMostType = -1;

    //prints the totals for each bamboo type and tracks the top 3 most common types
    for (int i = 0; i <= 9; i++){
        int total = getQuantityOfBambooType(head, i);
        if (total > 0){
            if(total > firstMost){
                thirdMost = secondMost;
                thirdMostType = secondMostType;
                secondMost = firstMost;
                secondMostType = firstMostType;
                firstMost = total;
                firstMostType = i;
            } else if (total > secondMost){
                thirdMost = secondMost;
                thirdMostType = secondMostType;
                secondMost = total;
                secondMostType = i;
            } else if (total > thirdMost){
                thirdMost = total;
                thirdMostType = i;
            }

            fprintf(reportFile, "Type %d: %d\n", i, total);
        }
    }
    
    //prints the top 3 most common bamboo types
    if (firstMostType != -1){
        fprintf(reportFile, "Top 3 bamboo types:\n");
        fprintf(reportFile, "1. Type %d with %d bamboo\n", firstMostType, firstMost);
    } 
    if (secondMostType != -1){
        fprintf(reportFile, "2. Type %d with %d bamboo\n", secondMostType, secondMost);
    } else {
        fprintf(reportFile, "N/A\n");
    }
    if (thirdMostType != -1){
        fprintf(reportFile, "3. Type %d with %d bamboo\n", thirdMostType, thirdMost);
    } else {
        fprintf(reportFile, "N/A\n");
    }

    //prints each supplier and their contribution percentage
    fprintf(reportFile, "\nSupplier Contribution Percentages:\n");
    for (struct Shipment *current = *head; current != NULL; current = current->next){
        int alreadyListed = 0;
        //ensures each supplier is only listed once
        for (struct Shipment *check = *head; check != current; check = check->next){
            if (check->supplierID == current->supplierID){
                alreadyListed = 1;
                break;
            }
        }
        if (alreadyListed == 0){
            int percent = getPercentOfBambooFromSupplier(head, current->supplierID);
            fprintf(reportFile, "Supplier ID %d: %d%% of total bamboo\n", current->supplierID, percent);
        }
    }
    
    fclose(reportFile);
    printf("Report generated successfully as 'report.txt'.\n");
}

//main function with menu loop
int main(int argc, char *argv[]) {
    int running = 1;

    //gets current time for date validation
    time_t now = time(NULL);
    
    int currentYear = localtime(&now)->tm_year + 1900;
    int currentMonth = localtime(&now)->tm_mon + 1;
    int currentDay = localtime(&now)->tm_mday;
    int currentDateValue = currentYear * 10000 + currentMonth * 100 + currentDay;

    struct Shipment *head = NULL;
    struct Shipment *tail = NULL;
    int length = 0;


    printf("Welcome to Mochi's Bamboo Supply Manager\n");
    

    while(running == 1) {
        int userChoice = 0;
        char inputBuffer[100];

        printMenu();

        if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
            sscanf(inputBuffer, "%d", &userChoice);
        } else {
            userChoice = 0;
        }

        switch(userChoice) {
            case 1: 
                printInventory(head);
                break;
            case 2:
                char filename[100];
                printf("Enter the filename to load shipments from: ");
                if (fgets(filename, sizeof(filename), stdin) != NULL) {
                    // Remove newline character from filename if present
                    size_t len = strlen(filename);
                    if (len > 0 && filename[len - 1] == '\n') {
                        filename[len - 1] = '\0';
                    }
                    loadFile(filename, &head, &tail, &length, currentDateValue);
                } else {
                    printf("Invalid file input.\n");
                }
                
                break;
            case 3:
                addShipment(&head, &tail, &length, currentDateValue);
                break;
            case 4:
                removeShipment(&head, &tail, &length);
                break;
            case 5:
                searchShipment(&head, &tail, &length);
                break;
            case 6:
                sortShipment(&head, &tail, &length);
                break;
            case 7:
                generateReport(&head);
                break;
            default:
                running = 0;
                printf("Thank you for using Mochi's Bamboo Supply Manager\n");
                break;
        }
    }
}