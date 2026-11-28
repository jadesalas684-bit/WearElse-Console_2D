#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#define MAX_ITEMS 100
#define TEXT_SIZE 100
#define LINE_WIDTH 58

struct Clothing {
    char name[50];
    char category[20];
    char color[30];
    char footwearType[30];
    char occasion[20];
};

struct Clothing myWardrobe[MAX_ITEMS];
struct Clothing randomWardrobe[MAX_ITEMS];
int myCount = 0;
int randomCount = 0;

int readNumber(const char prompt[]);
void readText(const char prompt[], char text[], int size);
void readRequiredText(const char prompt[], char text[], int size);
int askYesNo(const char prompt[]);
void showHeader(const char title[]);
void pressEnter(void);
void displayMainMenu(void);
void actualWardrobeMenu(void);
void addClothing(void);
void displayWardrobe(struct Clothing wardrobe[], int count, const char title[]);
void removeClothing(void);
void deleteAllClothes(void);
void generateRandomWardrobe(void);
int sameText(const char first[], const char second[]);
int isNeutralColor(const char color[]);
int isDarkColor(const char color[]);
int isLightColor(const char color[]);
int matchesColorScheme(const char top[], const char bottom[],
                       const char footwear[], int scheme);
void generateOutfit(struct Clothing wardrobe[], int count, const char source[]);

int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));

    do {
        displayMainMenu();
        choice = readNumber("Enter selection: ");

        switch (choice) {
            case 1:
                actualWardrobeMenu();
                break;
            case 2:
                generateRandomWardrobe();
                pressEnter();
                break;
            case 3:
                generateOutfit(myWardrobe, myCount, "MY ACTUAL WARDROBE");
                pressEnter();
                break;
            case 4:
                if (randomCount == 0) {
                    showHeader("SURPRISE OUTFIT - RANDOM WARDROBE");
                    printf("The random wardrobe has not been generated yet.\n");
                    printf("Generate it first using option 2.\n");
                } else {
                    generateOutfit(randomWardrobe, randomCount,
                               "RANDOMLY GENERATED WARDROBE");
                }
                pressEnter();
                break;
            case 0:
                showHeader("EXIT APPLICATION");
                printf("Thank you for using WearElse!\n");
                printf("Your wardrobes will reset when the program closes.\n");
                break;
            default:
                printf("\nInvalid selection. Please choose 0 to 4.\n");
                pressEnter();
        }
    } while (choice != 0);

    return 0;
}

int readNumber(const char prompt[])
{
    char line[TEXT_SIZE];
    char extra;
    int number;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) return -1;

        /* Accept one integer only; reject entries such as 2abc. */
        if (sscanf(line, "%d %c", &number, &extra) == 1) {
            return number;
        }

        printf("Invalid input. Please enter a number.\n");
    }
}

void readText(const char prompt[], char text[], int size)
{
    size_t length;

    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }

    length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

void readRequiredText(const char prompt[], char text[], int size)
{
    do {
        readText(prompt, text, size);
        if (text[0] == '\0') {
            printf("This field cannot be empty. Please try again.\n");
        }
    } while (text[0] == '\0');
}

int askYesNo(const char prompt[])
{
    char answer[TEXT_SIZE];

    while (1) {
        readText(prompt, answer, sizeof(answer));
        if (sameText(answer, "Y") || sameText(answer, "YES")) return 1;
        if (sameText(answer, "N") || sameText(answer, "NO")) return 0;
        printf("Please enter Y or N.\n");
    }
}

void showHeader(const char title[])
{
    int length = (int)strlen(title);
    int spaces = (LINE_WIDTH - length) / 2;
    int i;

    printf("\n");
    for (i = 0; i < LINE_WIDTH; i++) printf("=");
    printf("\n");
    for (i = 0; i < spaces; i++) printf(" ");
    printf("%s\n", title);
    for (i = 0; i < LINE_WIDTH; i++) printf("=");
    printf("\n");
}

void pressEnter(void)
{
    char line[TEXT_SIZE];
    printf("\nPress ENTER to continue...");
    fgets(line, sizeof(line), stdin);
}

void displayMainMenu(void)
{
    showHeader("WEARELSE - MAIN DASHBOARD");
    printf("[1] My Actual Wardrobe\n");
    printf("[2] Generate a Random Wardrobe\n");
    printf("[3] Surprise Me! (Actual Clothes)\n");
    printf("[4] Surprise Me! (Random Clothes)\n");
    printf("[0] Exit Application\n");
    printf("==========================================================\n");
}

void actualWardrobeMenu(void)
{
    int choice;

    do {
        showHeader("MY ACTUAL WARDROBE");
        printf("[1] Add Clothing Item\n");
        printf("[2] View My Wardrobe\n");
        printf("[3] Remove a Clothing Item\n");
        printf("[4] Delete All Clothes\n");
        printf("[0] Return to Main Dashboard\n");
        printf("==========================================================\n");

        choice = readNumber("Enter selection: ");

        switch (choice) {
            case 1:
                addClothing();
                break;
            case 2:
                displayWardrobe(myWardrobe, myCount, "MY ACTUAL WARDROBE");
                pressEnter();
                break;
            case 3:
                removeClothing();
                pressEnter();
                break;
            case 4:
                deleteAllClothes();
                pressEnter();
                break;
            case 0:
                printf("\nReturning to Main Dashboard...\n");
                break;
            default:
                printf("\nInvalid selection.\n");
                pressEnter();
        }
    } while (choice != 0);
}

void addClothing(void)
{
    int categoryChoice;
    int occasionChoice;
    int addMore = 1;
    struct Clothing item;

    while (addMore == 1) {
        if (myCount >= MAX_ITEMS) {
            showHeader("WARDROBE LIMIT REACHED");
            printf("Your actual wardrobe can store up to %d items.\n", MAX_ITEMS);
            return;
        }

        showHeader("ADD CLOTHING ITEM");
        printf("Choose the category for this item:\n");
        printf("[1] TOP\n[2] BOTTOM\n[3] FOOTWEAR\n[0] Cancel\n\n");
        categoryChoice = readNumber("Enter category: ");

        if (categoryChoice == 0) return;
        if (categoryChoice < 1 || categoryChoice > 3) {
            printf("Invalid category. Please try again.\n");
            pressEnter();
            continue;
        }

        if (categoryChoice == 1) strcpy(item.category, "TOP");
        else if (categoryChoice == 2) strcpy(item.category, "BOTTOM");
        else strcpy(item.category, "FOOTWEAR");

        printf("\n");
        readRequiredText("Enter item name: ", item.name, sizeof(item.name));
        readRequiredText("Enter color: ", item.color, sizeof(item.color));

        if (strcmp(item.category, "FOOTWEAR") == 0) {
            readRequiredText("Enter footwear type (e.g., Sneakers, Sandals): ",
                     item.footwearType, sizeof(item.footwearType));
        } else {
            strcpy(item.footwearType, "N/A");
        }

        printf("\nOccasion:\n[1] School\n[2] Casual\n[3] Formal\n");
        printf("[4] Outdoor\n[5] Party\n[6] Any Occasion\n");
        occasionChoice = readNumber("Choose occasion: ");

        switch (occasionChoice) {
            case 1: strcpy(item.occasion, "School"); break;
            case 2: strcpy(item.occasion, "Casual"); break;
            case 3: strcpy(item.occasion, "Formal"); break;
            case 4: strcpy(item.occasion, "Outdoor"); break;
            case 5: strcpy(item.occasion, "Party"); break;
            case 6: strcpy(item.occasion, "Any"); break;
            default:
                printf("Invalid occasion. Item was not saved.\n");
                pressEnter();
                continue;
        }

        myWardrobe[myCount] = item;
        myCount++;
        printf("\nClothing item saved successfully!\n");

        if (myCount >= MAX_ITEMS) {
            printf("Your wardrobe has reached its item limit.\n");
            return;
        }

        addMore = askYesNo("Would you like to add more items? (Y/N): ");
    }
}

void displayWardrobe(struct Clothing wardrobe[], int count, const char title[])
{
    int i;

    showHeader(title);
    if (count == 0) {
        printf("Your wardrobe is currently empty.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\nITEM %d\n", i + 1);
        printf("Name          : %s\n", wardrobe[i].name);
        printf("Category      : %s\n", wardrobe[i].category);
        printf("Color         : %s\n", wardrobe[i].color);
        printf("Footwear Type : %s\n", wardrobe[i].footwearType);
        printf("Occasion      : %s\n", wardrobe[i].occasion);
    }
    printf("\nTotal items: %d\n", count);
}

void removeClothing(void)
{
    int itemNumber;
    int i;

    showHeader("REMOVE A CLOTHING ITEM");
    if (myCount == 0) {
        printf("Your actual wardrobe is empty.\n");
        return;
    }

    displayWardrobe(myWardrobe, myCount, "SELECT AN ITEM TO REMOVE");
    itemNumber = readNumber("Enter item number to remove (0 to cancel): ");

    if (itemNumber == 0) return;
    if (itemNumber < 1 || itemNumber > myCount) {
        printf("Invalid item number. No item was removed.\n");
        return;
    }

    if (!askYesNo("Are you sure you want to remove this item? (Y/N): ")) {
        printf("Removal cancelled.\n");
        return;
    }

    for (i = itemNumber - 1; i < myCount - 1; i++) {
        myWardrobe[i] = myWardrobe[i + 1];
    }
    myCount--;
    printf("Clothing item removed successfully.\n");
}

void deleteAllClothes(void)
{
    showHeader("DELETE ALL CLOTHES");
    if (myCount == 0) {
        printf("Your actual wardrobe is already empty.\n");
        return;
    }

    if (askYesNo("Delete every item in your actual wardrobe? (Y/N): ")) {
        myCount = 0;
        printf("All clothes have been deleted.\n");
    } else {
        printf("Delete operation cancelled.\n");
    }
}

void generateRandomWardrobe(void)
{
    const char *topNames[] = {"T-Shirt", "Polo Shirt", "Blouse", "Sweater", "Hoodie"};
    const char *bottomNames[] = {"Jeans", "Slacks", "Shorts", "Skirt", "Joggers"};
    const char *footwearNames[] = {"Sneakers", "Loafers", "Sandals", "Boots", "Flats"};
    const char *footwearTypes[] = {"Athletic", "Casual", "Formal", "Open-toe", "Boots"};
    const char *colors[] = {"Black", "White", "Blue", "Gray", "Beige", "Brown", "Red"};
    int i;
    int index = 0;

    for (i = 0; i < 5; i++) {
        strcpy(randomWardrobe[index].name, topNames[rand() % 5]);
        strcpy(randomWardrobe[index].category, "TOP");
        strcpy(randomWardrobe[index].color, colors[rand() % 7]);
        strcpy(randomWardrobe[index].footwearType, "N/A");
        strcpy(randomWardrobe[index].occasion, "Any");
        index++;

        strcpy(randomWardrobe[index].name, bottomNames[rand() % 5]);
        strcpy(randomWardrobe[index].category, "BOTTOM");
        strcpy(randomWardrobe[index].color, colors[rand() % 7]);
        strcpy(randomWardrobe[index].footwearType, "N/A");
        strcpy(randomWardrobe[index].occasion, "Any");
        index++;

        strcpy(randomWardrobe[index].name, footwearNames[rand() % 5]);
        strcpy(randomWardrobe[index].category, "FOOTWEAR");
        strcpy(randomWardrobe[index].color, colors[rand() % 7]);
        strcpy(randomWardrobe[index].footwearType, footwearTypes[rand() % 5]);
        strcpy(randomWardrobe[index].occasion, "Any");
        index++;
    }

    randomCount = index;
    showHeader("RANDOM WARDROBE GENERATED");
    printf("A separate random wardrobe has been generated.\n");
    printf("It contains 5 TOPS, 5 BOTTOMS, and 5 FOOTWEAR items.\n");
    displayWardrobe(randomWardrobe, randomCount, "RANDOM WARDROBE ITEMS");
}

int sameText(const char first[], const char second[])
{
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0') {
        char a = first[i];
        char b = second[i];

        if (a >= 'A' && a <= 'Z') a = (char)(a + ('a' - 'A'));
        if (b >= 'A' && b <= 'Z') b = (char)(b + ('a' - 'A'));
        if (a != b) return 0;
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

int isNeutralColor(const char color[])
{
    return sameText(color, "Black") || sameText(color, "White") ||
           sameText(color, "Gray") || sameText(color, "Grey") ||
           sameText(color, "Beige") || sameText(color, "Brown") ||
           sameText(color, "Cream") || sameText(color, "Navy");
}

int isDarkColor(const char color[])
{
    return sameText(color, "Black") || sameText(color, "Navy") ||
           sameText(color, "Blue") || sameText(color, "Gray") ||
           sameText(color, "Grey") || sameText(color, "Brown") ||
           sameText(color, "Burgundy") || sameText(color, "Dark Green");
}

int isLightColor(const char color[])
{
    return sameText(color, "White") || sameText(color, "Beige") ||
           sameText(color, "Cream") || sameText(color, "Light Blue") ||
           sameText(color, "Pastel Pink") || sameText(color, "Yellow") ||
           sameText(color, "Light Gray") || sameText(color, "Light Grey");
}

int matchesColorScheme(const char top[], const char bottom[],
                       const char footwear[], int scheme)
{
    if (scheme == 1) return 1;

    if (scheme == 2) {
        return isNeutralColor(top) && isNeutralColor(bottom) &&
               isNeutralColor(footwear);
    }

    if (scheme == 3) {
        return sameText(top, bottom) && sameText(bottom, footwear);
    }

    if (scheme == 4) {
        return isDarkColor(top) && isDarkColor(bottom) &&
               isDarkColor(footwear);
    }

    if (scheme == 5) {
        return isLightColor(top) && isLightColor(bottom) &&
               isLightColor(footwear);
    }

    return 0;
}

void generateOutfit(struct Clothing wardrobe[], int count, const char source[])
{
    const char *occasions[] = {"School", "Casual", "Formal", "Outdoor", "Party"};
    const char *schemeNames[] = {
        "Any Color Combination", "Neutral Colors", "Monochromatic",
        "Dark Tones", "Light Tones"
    };
    int occasionChoice;
    int schemeChoice;
    int topIndex = -1;
    int bottomIndex = -1;
    int footwearIndex = -1;
    int validOutfits = 0;
    int i, j, k;

    showHeader("GENERATE YOUR OUTFIT");

    if (count == 0) {
        printf("The selected wardrobe is empty.\n");
        printf("Add clothes or generate a random wardrobe first.\n");
        return;
    }

    /* STEP 1: Ask the user for the occasion. */
    printf("OUTFIT PREFERENCES\n\n");
    printf("What occasion are you dressing for?\n");
    printf("[1] School\n");
    printf("[2] Casual\n");
    printf("[3] Formal\n");
    printf("[4] Outdoor\n");
    printf("[5] Party\n");
    occasionChoice = readNumber("Enter your preferred occasion: ");

    if (occasionChoice < 1 || occasionChoice > 5) {
        printf("Invalid occasion selection. Outfit generation cancelled.\n");
        return;
    }

    /* STEP 2: Ask the user for the color scheme. */
    printf("\nWhat color scheme would you like?\n");
    printf("[1] Any Color Combination\n");
    printf("[2] Neutral Colors\n");
    printf("[3] Monochromatic (same color for all pieces)\n");
    printf("[4] Dark Tones\n");
    printf("[5] Light Tones\n");
    schemeChoice = readNumber("Enter your preferred color scheme: ");

    if (schemeChoice < 1 || schemeChoice > 5) {
        printf("Invalid color scheme selection. Outfit generation cancelled.\n");
        return;
    }

    /* STEP 3: Find combinations matching BOTH user preferences. */
    for (i = 0; i < count; i++) {
        if (strcmp(wardrobe[i].category, "TOP") != 0) continue;
        if (strcmp(wardrobe[i].occasion, occasions[occasionChoice - 1]) != 0 &&
            strcmp(wardrobe[i].occasion, "Any") != 0) continue;

        for (j = 0; j < count; j++) {
            if (strcmp(wardrobe[j].category, "BOTTOM") != 0) continue;
            if (strcmp(wardrobe[j].occasion, occasions[occasionChoice - 1]) != 0 &&
                strcmp(wardrobe[j].occasion, "Any") != 0) continue;

            for (k = 0; k < count; k++) {
                if (strcmp(wardrobe[k].category, "FOOTWEAR") != 0) continue;
                if (strcmp(wardrobe[k].occasion, occasions[occasionChoice - 1]) != 0 &&
                    strcmp(wardrobe[k].occasion, "Any") != 0) continue;

                if (matchesColorScheme(wardrobe[i].color,
                                       wardrobe[j].color,
                                       wardrobe[k].color,
                                       schemeChoice)) {
                    validOutfits++;

                    /* Reservoir selection: choose randomly among valid outfits. */
                    if (rand() % validOutfits == 0) {
                        topIndex = i;
                        bottomIndex = j;
                        footwearIndex = k;
                    }
                }
            }
        }
    }

    /* STEP 4: Display a matching outfit or explain why none was found. */
    showHeader("OUTFIT RECOMMENDATION");
    printf("Wardrobe      : %s\n", source);
    printf("Occasion      : %s\n", occasions[occasionChoice - 1]);
    printf("Color scheme  : %s\n\n", schemeNames[schemeChoice - 1]);

    if (validOutfits == 0) {
        printf("No complete outfit matches BOTH preferences.\n");
        printf("Try a different occasion or color scheme,\n");
        printf("or add more clothing items to this wardrobe.\n");
        return;
    }

    printf("TOP      : %s - %s\n",
           wardrobe[topIndex].name, wardrobe[topIndex].color);
    printf("BOTTOM   : %s - %s\n",
           wardrobe[bottomIndex].name, wardrobe[bottomIndex].color);
    printf("FOOTWEAR : %s - %s\n",
           wardrobe[footwearIndex].name, wardrobe[footwearIndex].color);
    printf("\nA matching outfit has been generated!\n");
}
