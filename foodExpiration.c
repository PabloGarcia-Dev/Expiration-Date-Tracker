/*                                                   Expiration Date Tracker v0.7
                                                       by: Pablo Garcia-Larreal


Log: v0.1 - 10/21/2025 - Started writing the main interface of the project as well as the beginning phase of the pantry-writing function.
Log: v0.2 - 10/23/2025 - New-Pantry-Creating function was created and works well, as well as various cosmetic changes.
Log: v0.3 - 11/07/2025 - The Pantry now accepts items to be added into the program. It organizes them by expiration date and prints them out.
Log: v0.4 - 11/08/2025 - The Pantry is now able to print out the current linked list with all of the items and now saves them onto the loaded file.
Log: v0.5 - 11/08/2025 - Various Cosmetic Changes.
Log: v0.6 - 11/10/2025 - The user is now able to load a pre-existing pantry as well as add items onto it. Also updated the file path of all of the pantries so that it is no longer hard-coded onto the program and the program is able to create it's own folder.
Log: v0.7 - 11/10/2025 - Added input validation for item date based on year, month, and day. Also made it so that you can only work with one pantry at a time as to not overwrite and loose a pantry.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <direct.h>
#include <errno.h>
#include <io.h>

#define MAX_PATH 260

char fullFilePath[MAX_PATH] = "";

typedef struct foodItem{
    char foodName[30];
    char category[30];
    int day, month, year;
    struct foodItem* next;
    struct foodItem* prev;
}foodItem;

//Prototypes:
int programMenu(int* continueLoop, foodItem** pantry, int* pantryFlag, char* fileNameBuffer);
void ensurePantriesFolderExists(char* pantriesDir);
int newPantry(char* fileNameBuffer);
int fileNameChecker();
void loadList(foodItem** pantry, int* pantryFlag, char* fileNameBuffer);
foodItem* populatePantry(foodItem** pantry);
int checkValidDate(foodItem* newFoodItem);
int isLeapYear(int year);
foodItem* createFoodItem();
int compareDates(foodItem* a, foodItem* b);
void printPantryOnConsole(foodItem** pantry);
void savePantry(foodItem* pantry, char* fileNameBuffer);
void fileHeader(char* fileNameBuffer);
void editItem(foodItem** pantry);
foodItem* findItem(foodItem* currentNode, char* editItemBuffer);
void freeList(foodItem* head);

int main(){
    int continueLoop = 1;
    int pantryFlag = 0;
    foodItem* pantry = NULL;
    char fileNameBuffer[40] = "\0";

    printf("\tFood Expiration Date Tracker\n");
    
    while(continueLoop){
        continueLoop = programMenu(&continueLoop, &pantry, &pantryFlag, fileNameBuffer);
    }

    system("cls");
    savePantry(pantry, fileNameBuffer);
    printf("All Items Have been Saved onto your Pantry File\n");
    freeList(pantry);
    printf("Thank you for using the Pantry!");

    return 0;
}

int programMenu(int* continueLoop, foodItem** pantry, int* pantryFlag, char* fileNameBuffer){
    int choice;

    if(*pantryFlag){
        printf("Pntry: %s", fileNameBuffer);
        printf("\n%-30s %-30s %-10s\n", "Food Name", "Category", "Expiration");
        printf("-----------------------------------------------------------------------------\n");
        if(!(*pantry)){
            printf("The Pantry is currently empty... Add items onto it!\n\n");
        }
        else{
            printPantryOnConsole(pantry);
        }
    }
    printf("Choices:\n");
    printf("1. Start new Pantry\n");
    printf("2. Load pre-existing Pantry\n");
    printf("3. Add new item\n");
    printf("4. Edit item\n");
    printf("5. Erase all expired items\n");
    printf("6. Save loaded list and exit\n");
    printf("Choice: ");
    scanf("%d", &choice);
    getchar(); //Needed to clear the new line from input buffer after using scanf()

    switch (choice){
    case 1:
        int success;

        if(*fileNameBuffer != '\0'){
            system("cls");
            printf("Sorry, can only work with one Pantry at a time...\n");

            Sleep(1000); //Used to delay the program by 1 second
            printf("Hit any key to continue...");
            _getch();
            system("cls");
            return 1;
        }
        else{
            system("cls");  //Used to clean the console 
            printf("Let's Start a new Pantry!\n");
            success = newPantry(fileNameBuffer);
            if(!success){
                printf("Improper Pantry name... Return to menu and try again.\n");
            }else{
                printf("New Pantry created successfully! The File will be created once you exit the program\n");
                *pantryFlag = 1;
            }

            Sleep(1000); //Used to delay the program by 1 second
            printf("Hit any key to continue...");
            _getch();
            system("cls");
            return 1;
        }
        break;
    case 2:
        if(*fileNameBuffer != '\0'){
            system("cls");
            printf("Sorry, can only work with one Pantry at a time...\n");

            Sleep(1000); //Used to delay the program by 1 second
            printf("Hit any key to continue...");
            _getch();
            system("cls");
            return 1;
        }
        else{
            system("cls");
            printf("Let's Load a Pantry onto the system!\n");
            loadList(pantry, pantryFlag, fileNameBuffer);

            Sleep(1000); //Used to delay the program by 1 second
            printf("Hit any key to continue...");
            _getch();
            system("cls");
            return 1;
        }
        break;
    case 3:
        system("cls");
        if(fullFilePath[0] == '\0'){
            printf("\nERROR: No Pantry loaded. Please create or load an new Pantry first.");
            Sleep(1000); //Used to delay the program by 1 second
            printf("\nHit any key to continue...");
            _getch();
            system("cls");
            return 1;
        }
        printf("Let's Add a new Item to your Pantry!\n");
        *pantry = populatePantry(pantry);
        
        printf("Item Added Successfully!\n");
        Sleep(1000); //Used to delay the program by 1 second
        printf("Hit any key to continue...");
        _getch();
        system("cls");
        return 1;
        break;
    case 4:
        system("cls");
        if(fullFilePath[0] == '\0'){
            printf("\nERROR: No Pantry loaded. Please create or load an new Pantry.");
        }else{
            printf("Item Editing:");
            editItem(pantry);
        }

        Sleep(1000); //Used to delay the program by 1 second
        printf("\nHit any key to continue...");
        _getch();
        system("cls");
        return 1;
        break;
    case 5:
        system("cls");
        if(fullFilePath[0] == '\0'){
            printf("\nERROR: No Pantry loaded. Please create or load a new Pantry.");
        }else{
            printf("Test 5");
        }

        Sleep(1000); //Used to delay the program by 1 second
        printf("\nHit any key to continue...");
        _getch();
        system("cls");
        return 1;
        break;
    case 6:
        system("cls");
        printf("Saving and Exiting Program");
        Sleep(1000);
        printf(".");
        Sleep(1000);
        printf(".");
        Sleep(1000);
        printf(".");
        Sleep(1000);
        return 0;
        break;
    default:
        system("cls");
        printf("Invalid Option... Try again.\n");
        Sleep(1000);
        printf("Hit any key to continue...\n");
        _getch();
        return 1;
        break;
    }
}

void ensurePantriesFolderExists(char* pantriesDir){
    if(_mkdir(pantriesDir) == 0){ //Tries to create a new folder, if the folder is created successfullt, _mkdir() returns 0
        printf("Pantries folder created Successfully!\n");
    }else{
        if(errno != EEXIST){                  //errno is a global variable that tells you why a system function failed.
            printf("ERROR: Could not create Pantries folder.\n"); //If the pantry could not be created, return error message
        }
    }
}

int newPantry(char* fileNameBuffer){
    char currentDirectory[MAX_PATH];
    char pantriesDirectory[MAX_PATH];
    int fileChecker;

    if(_getcwd(currentDirectory, sizeof(currentDirectory)) == NULL ){
        printf("ERROR: Could not get current directory.\n");
        return 0;
    }

    snprintf(pantriesDirectory, sizeof(pantriesDirectory), "%s\\Pantries", currentDirectory); //Used to append the pantries dirrectory onto the current directory to create the path that the Pantries folder will be created in.
    ensurePantriesFolderExists(pantriesDirectory);

    do{
        printf("Enter the name of the Pantry: ");
        fgets(fileNameBuffer, (sizeof(char)*40), stdin);
        if(fileNameBuffer[strlen(fileNameBuffer) - 1] == '\n'){
            fileNameBuffer[strlen(fileNameBuffer) - 1] = '\0';
        }
        
        //Creating the File name & Path
        snprintf(fullFilePath, MAX_PATH, "%s\\%s.txt", pantriesDirectory, fileNameBuffer);
        
        fileChecker = fileNameChecker();
    }while(fileChecker);

    return 1;
}

int fileNameChecker(){
    //Opening file to see if it exists
    FILE* pFile = fopen(fullFilePath, "r");

    if(pFile == NULL){
        return 0;
    }
    printf("Pantry already exists... Try again.\n");
    fclose(pFile);
    return 1;
    
}

void loadList(foodItem** pantry, int* pantryFlag, char* fileNameBuffer){
    char currentDirectory[MAX_PATH];
    char pantriesDirectory[MAX_PATH];
    struct _finddata_t fileData; //This is a structure defined in <io.h> that holds information about a file or directory found during a search.
    intptr_t hFile; //This is a handle (an integer-like ID) that represents the search operation for the different files.
    char fileChoice[30];
    int fileFoundFlag = 0;

    if(_getcwd(currentDirectory, sizeof(currentDirectory)) == NULL ){
        printf("ERROR: Could not get current directory.\n");
        return;
    }

    snprintf(pantriesDirectory, sizeof(pantriesDirectory), "%s\\Pantries", currentDirectory); //Used to append the pantries dirrectory onto the current directory to create the path that the Pantries folder will be created in.
    ensurePantriesFolderExists(pantriesDirectory);

    printf("Available Pantries:\n");
    char searchPath[MAX_PATH];
    snprintf(searchPath, sizeof(searchPath), "%s\\*.txt", pantriesDirectory);

    hFile = _findfirst(searchPath, &fileData);
    if(hFile == -1){
        printf("No Pantries found...\n");
        printf("Try creating a new Pantry!\n");
        return;
    }

    do{
        printf("- %s\n", fileData.name);
        fileFoundFlag = 1;
    } while (_findnext(hFile, &fileData) == 0);
    _findclose(hFile);

    if (!fileFoundFlag) {
        printf("No pantry files found.\n");
        return;
    }

    printf("Enter the name of the Pantry you want to load (without .txt): ");
    fgets(fileChoice, sizeof(fileChoice), stdin);
    if(fileChoice[strlen(fileChoice) - 1] == '\n'){
        fileChoice[strlen(fileChoice) - 1] = '\0';
    }
    
    snprintf(fullFilePath, MAX_PATH, "%s\\%s.txt", pantriesDirectory, fileChoice);
    strcpy(fileNameBuffer, fileChoice);

    //Opening File to Load it up
    FILE* pFile = fopen(fullFilePath, "r");
    if (!pFile) {
    printf("ERROR: Could not open file...\n");
    return;
    }

    char line[200];
    while (fgets(line, sizeof(line), pFile)) {
        if (strstr(line, "-----------------------------------------------------------------")) { //Searching for an instance of "------" so we know that the next lines are the items we want
            break; // found the separator, start reading food items next
        }
    }

    while(fgets(line, sizeof(line), pFile)){
        if (line[0] == '\n' || line[0] == '\r') continue; //Skip blank lines

        foodItem* newFoodItem = createFoodItem();
        sscanf(line, "%29[^\t\n] %29[^\t\n] %d/%d/%d",
               newFoodItem->foodName,
               newFoodItem->category,
               &(newFoodItem->month),
               &(newFoodItem->day),
               &(newFoodItem->year));

        for (int i = strlen(newFoodItem->foodName)-1; i >= 0 && newFoodItem->foodName[i]==' '; i--)
            newFoodItem->foodName[i] = '\0';
        for (int i = strlen(newFoodItem->category)-1; i >= 0 && newFoodItem->category[i]==' '; i--)
            newFoodItem->category[i] = '\0';

        foodItem* walker = *pantry;
        foodItem* prev = NULL;
        while(walker && compareDates(newFoodItem, walker) > 0){
            prev = walker;
            walker = walker->next;
        }
        //Case 1: Insert at beginning
        if(*pantry == NULL){
            *pantry = newFoodItem;
        }else if (prev == NULL) {
            newFoodItem->next = *pantry;
            (*pantry)->prev = newFoodItem;
            *pantry = newFoodItem;
        }
        //Case 2: Insert between prev and walker
        else {
            newFoodItem->next = walker;
            newFoodItem->prev = prev;
            prev->next = newFoodItem;
            if (walker)
                walker->prev = newFoodItem;
        }
    }
    fclose(pFile);
    *pantryFlag = 1;
    printf("Pantry \"%s\" loaded successfully!\n", fileChoice);
    return;
}

foodItem* populatePantry(foodItem** pantry){
    foodItem* newFood = NULL;
    newFood = createFoodItem();

    printf("Food Item Name: ");
    fgets(newFood->foodName, sizeof(newFood->foodName), stdin);
    newFood->foodName[strcspn(newFood->foodName, "\n")] = '\0'; // remove trailing newline

    printf("Category of your item: ");
    fgets(newFood->category, sizeof(newFood->category), stdin);
    newFood->category[strcspn(newFood->category, "\n")] = '\0'; // remove trailing newline


    //Input validation to make sure that the date inputted by the user is valid
    do{
        printf("Food Item's Expiration Date (MM/DD/YYYY): ");
        scanf("%d/%d/%d", &newFood->month, &newFood->day, &newFood->year);
    }while(checkValidDate(newFood) == 0);
    getchar(); //Needed to clear the new line from input buffer after using scanf()


    if(*pantry == NULL){
        *pantry = newFood;
        return *pantry;
    }
    else{

        foodItem* walker = *pantry;
        foodItem* prev = NULL;
        while(walker && compareDates(newFood, walker) > 0){
            prev = walker;
            walker = walker->next;
        }
        //Case 1: Insert at beginning
        if (prev == NULL) {
            newFood->next = *pantry;
            (*pantry)->prev = newFood;
            *pantry = newFood;
        }
        //Case 2: Insert between prev and walker
        else {
            newFood->next = walker;
            newFood->prev = prev;
            prev->next = newFood;
            if (walker)
                walker->prev = newFood;
            }
        }
    return *pantry;    
}

int checkValidDate(foodItem* newFoodItem){
    time_t rawTime = 0; //Time since January 1, 1970
    struct tm *pTime = NULL;
    time(&rawTime);
    pTime = localtime(&rawTime);
    int currentYear = pTime->tm_year + 1900;

    //Checking the Year
    if(newFoodItem->year < (currentYear - 1)){
        if(newFoodItem->year > (currentYear + 15)){
            printf("Impossible year for an item...\n");
            printf("Try inputting a different item date!\n");
            return 0;
        }
        printf("Item is too old to use, toss immedietly...\n");
        printf("Try inputting a different item date!\n");
        return 0;
    }

    //Checking the Month
    if(newFoodItem->month < 1 || newFoodItem->month > 12){
        printf("Impossible month for an item...\n");
        printf("Try inputting a different item date!\n");
        return 0;
    }

    //Checking the Days
    int daysInMonths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(newFoodItem->month == 2 && isLeapYear(newFoodItem->year)){
        daysInMonths[1] = 29;
    }
    if(newFoodItem->day < 1 || newFoodItem->day > daysInMonths[newFoodItem->month - 1]){
        printf("Impossible day for an item based on the month and year...\n");
        printf("Try inputting a different item date!\n");
        return 0;
    }
    return 1;
}

int isLeapYear(int year){
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

foodItem* createFoodItem(){
    foodItem* temp = malloc(sizeof(foodItem));
    if (!temp) {
    printf("Memory allocation failed!\n");
    exit(1);
    }

    temp->next = NULL;
    temp->prev = NULL;

    return temp;
}

int compareDates(foodItem* a, foodItem* b){
    if(a->year != b->year){
        return  a->year - b->year;
    }
    if(a->month != b->month){
        return  a->month - b->month;
    }
    if(a->day != b->day){
        return  a->day - b->day;
    }
    return 0;
}

void printPantryOnConsole(foodItem** pantry){
    foodItem* head = *pantry;

    while(head != NULL){
        printf("%-30s %-30s %02d/%02d/%04d\n", head->foodName, head->category, head->month, head->day, head->year);
        head = head->next;
    }
    printf("\n");
}

void savePantry(foodItem* pantry, char* fileNameBuffer){
    //Creating the File Header for the Pantry
    fileHeader(fileNameBuffer);
    //Opening appending the current Pantry onto the Loaded Pantry File
    FILE* pFile = fopen(fullFilePath, "a");
    if(pFile == NULL){
        printf("ERROR: Could not create file...\n");
        return;
    }

    foodItem* head = pantry;
    while(head != NULL){
        fprintf(pFile, "\n%-30s %-30s %02d/%02d/%04d", head->foodName, head->category, head->month, head->day, head->year);
        head = head->next;
    }

    fclose(pFile); //Closing File

}

void fileHeader(char* fileNameBuffer){
    //Opening File (Make sure to close) w/ error hadling
    FILE* pFile = fopen(fullFilePath, "w");
    if(pFile == NULL){
        printf("ERROR: Could not create file...\n");
        return;
    }
 
    fprintf(pFile, "Pantry name: %s\nCreated: %s\n\nPantry Items:", fileNameBuffer, __DATE__);  //Adding title to the Pantry
    fprintf(pFile,"\n%-30s %-30s %-10s\n", "Food Name", "Category", "Expiration");
    fprintf(pFile,"-----------------------------------------------------------------------------");

    fclose(pFile); //Closing File
}

void editItem(foodItem** pantry){
    char editItemBuffer[30];
    int choice;

    printf("Enter the name of the item you want to edit:");
    fgets(editItemBuffer, sizeof(editItemBuffer), stdin);
    editItemBuffer[strcspn(editItemBuffer, "\n")] = '\0'; // remove trailing newline

    foodItem* itemFound;

    itemFound = findItem(*pantry, editItemBuffer);
    
    if(itemFound == NULL){
        printf("Item does not exist");
    }
    else{
        printf("What would you like to edit?\n");
        printf("1. Item Name\n");
        printf("2. Item Category\n");
        printf("3. Expiration Date\n");
        scanf("%d", &choice);
        getchar();

        switch(choice){
            case 1:
                printf("Name-Change: ");
                fgets(itemFound->foodName, sizeof(itemFound->foodName), stdin);
                itemFound->foodName[strcspn(itemFound->foodName, "\n")] = '\0'; // remove trailing newline
                break;
            case 2:
                printf("Category-Change: ");
                fgets(itemFound->category, sizeof(itemFound->category), stdin);
                itemFound->category[strcspn(itemFound->category, "\n")] = '\0'; // remove trailing newline
                break;
            case 3:
                printf("Expiration-Date-Change (MM/DD/YYYY): ");
                scanf("%d/%d/%d", &itemFound->month, &itemFound->day, &itemFound->year);
                getchar();
                break;
            default:
                printf("Invalid Input");
        }

    }
}


foodItem* findItem(foodItem* currentNode, char* editItemBuffer){
    // Base case
    if(currentNode == NULL){
        return NULL;
    }
    else if(_stricmp(currentNode->foodName, editItemBuffer) == 0){
        return currentNode;
    }

    // Recursion Case
    return findItem(currentNode->next, editItemBuffer);
}

void freeList(foodItem* head){
    foodItem* temp = head;

    while(head != NULL){
        temp = head;
        head = head->next;
        free(temp);
    }
} 
