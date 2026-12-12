#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define SCREEN_W 1200
#define SCREEN_H 820
#define MAX_CLOTHES 100
#define TEXT_LEN 80
#define PATH_LEN 512

#define HOME 0
#define CLOSET 1
#define OUTFITS 2
#define PROFILE 3

typedef struct {
    char name[TEXT_LEN];
    char category[20];
    char color[TEXT_LEN];
    char occasion[TEXT_LEN];
    char imagePath[PATH_LEN];
    Texture2D picture;
    int pictureLoaded;
} Clothing;

Clothing clothes[MAX_CLOTHES];
int clothesCount = 0;
int currentPage = HOME;

int addPanelOpen = 0;
int detailOpen = 0;
int selectedItem = -1;
int categoryChoice = 0;

char itemName[TEXT_LEN] = "";
char itemColor[TEXT_LEN] = "";
char itemCategory[20] = "Top";
char itemOccasion[TEXT_LEN] = "Any";
char statusMessage[160] = "Your wardrobe is ready.";
float statusTimer = 3.0f;

char categories[3][20] = {"Top", "Bottom", "Footwear"};
char occasions[6][20] = {"School", "Casual", "Formal", "Outdoor", "Party", "Any"};
char colorSchemes[5][25] = {"Any Color", "Neutral", "Monochromatic", "Dark Tones", "Light Tones"};

int selectedOccasions[5] = {0, 1, 0, 0, 0};
int selectedColorScheme = 0;

Color BG = {250, 249, 247, 255};
Color INK = {25, 25, 25, 255};
Color MUTED = {125, 125, 125, 255};
Color LINE = {232, 230, 226, 255};
Color SOFT = {242, 241, 238, 255};
Color UI_WHITE = {255, 255, 255, 255};

int WearElseChooseImage(char *outPath, int outSize);
int SameText(const char *first, const char *second);

int PointInRect(Vector2 point, Rectangle rect) {
    return CheckCollisionPointRec(point, rect);
}


void SetStatus(const char *message) {
    snprintf(statusMessage, sizeof(statusMessage), "%s", message);
    statusTimer = 3.5f;
}

int Button(Rectangle rect, const char *label, int dark) {
    Vector2 mouse = GetMousePosition();
    int hover = PointInRect(mouse, rect);
    Color fill = dark ? INK : UI_WHITE;
    Color text = dark ? UI_WHITE : INK;

    if (hover) {
        if (dark) fill = (Color){55, 55, 55, 255};
        else fill = SOFT;
    }

    DrawRectangleRounded(rect, 0.5f, 18, fill);

    if (!dark) {
        DrawRectangleRoundedLines(rect, 0.5f, 18, LINE);
    }

    DrawText(label,
             (int)(rect.x + (rect.width - MeasureText(label, 17)) / 2),
             (int)(rect.y + (rect.height - 17) / 2),
             17, text);

    if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return 1;
    }

    return 0;
}

void DrawTopBar(void) {
    DrawRectangle(0, 0, SCREEN_W, 74, UI_WHITE);
    DrawLine(0, 73, SCREEN_W, 73, LINE);
    DrawText("WEARELSE", 42, 24, 25, INK);
    DrawText("YOUR DIGITAL CLOSET", 190, 31, 11, MUTED);
    DrawText("A simpler way to organize what you wear.", 760, 30, 13, MUTED);
}

void DrawBottomNav(void) {
    Rectangle nav = {310, 738, 580, 60};
    char *labels[4] = {"Home", "Closet", "Outfits", "Profile"};
    int xPositions[4] = {355, 485, 625, 765};
    int i;

    DrawRectangleRounded(nav, 0.5f, 24, UI_WHITE);
    DrawRectangleRoundedLines(nav, 0.5f, 24, LINE);

    for (i = 0; i < 4; i++) {
        Rectangle hit = {(float)xPositions[i] - 12, 745, 112, 46};

        if (currentPage == i) {
            DrawRectangleRounded(hit, 0.5f, 18, (Color){232, 232, 232, 255});
        }

        DrawText(labels[i],
                 xPositions[i] + (88 - MeasureText(labels[i], 14)) / 2 - 12,
                 760, 14, currentPage == i ? INK : MUTED);

        if (PointInRect(GetMousePosition(), hit) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            currentPage = i;
            addPanelOpen = 0;
            detailOpen = 0;
        }
    }

    if (Button((Rectangle){914, 738, 62, 62}, "+", 1)) {
        addPanelOpen = 1;
        detailOpen = 0;
    }
}

void DrawEmptyCloset(void) {
    DrawRectangleRounded((Rectangle){490, 170, 220, 230}, 0.08f, 12,
                         (Color){239, 238, 235, 255});
    DrawRectangleRounded((Rectangle){525, 195, 150, 185}, 0.05f, 8,
                         (Color){220, 219, 215, 255});
    DrawRectangleRoundedLines((Rectangle){525, 195, 150, 185}, 0.05f, 8,
                              (Color){195, 193, 188, 255});
    DrawLine(600, 195, 600, 380, (Color){195, 193, 188, 255});
    DrawLine(525, 285, 675, 285, (Color){195, 193, 188, 255});

    DrawText("Welcome to WearElse", 430, 445, 29, INK);
    DrawText("Your closet is empty. Add your favorite pieces to get started.",
             300, 493, 17, MUTED);

    if (Button((Rectangle){170, 550, 860, 58}, "+   Add to Closet", 1)) {
        addPanelOpen = 1;
    }

    DrawText("TIP: Use the same plain background for all clothing photos.",
             350, 635, 14, MUTED);
}

void DrawClothingGrid(void) {
    Rectangle filters[4] = {
        {70, 190, 88, 38}, {168, 190, 88, 38},
        {266, 190, 105, 38}, {381, 190, 112, 38}
    };
    char *filterNames[4] = {"All", "Tops", "Bottoms", "Footwear"};
    int i, visibleIndex = 0;

    DrawText("MY CLOSET", 70, 112, 27, INK);
    DrawText("Your uploaded clothing pieces, all in one place.", 70, 148, 15, MUTED);

    for (i = 0; i < 4; i++) {
        int active = categoryChoice == i;
        DrawRectangleRounded(filters[i], 0.5f, 16, active ? INK : UI_WHITE);

        if (!active) {
            DrawRectangleRoundedLines(filters[i], 0.5f, 16, LINE);
        }

        DrawText(filterNames[i],
                 (int)(filters[i].x + (filters[i].width - MeasureText(filterNames[i], 14)) / 2),
                 (int)filters[i].y + 11, 14, active ? UI_WHITE : INK);

        if (PointInRect(GetMousePosition(), filters[i]) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            categoryChoice = i;
        }
    }

    if (clothesCount == 0) {
        DrawText("No clothing items in your closet yet.", 70, 285, 18, MUTED);
        if (Button((Rectangle){70, 330, 220, 48}, "+ Add Clothing", 1)) {
            addPanelOpen = 1;
        }
        return;
    }

    for (i = 0; i < clothesCount; i++) {
        int show = 0;
        int col, row;
        float x, y;
        Rectangle card, imageBox;

        if (categoryChoice == 0) show = 1;
        if (categoryChoice == 1 && strcmp(clothes[i].category, "Top") == 0) show = 1;
        if (categoryChoice == 2 && strcmp(clothes[i].category, "Bottom") == 0) show = 1;
        if (categoryChoice == 3 && strcmp(clothes[i].category, "Footwear") == 0) show = 1;

        if (!show) continue;

        col = visibleIndex % 4;
        row = visibleIndex / 4;
        x = 70 + col * 270;
        y = 250 + row * 220;

        card = (Rectangle){x, y, 250, 200};
        imageBox = (Rectangle){x + 8, y + 8, 234, 145};

        DrawRectangleRounded(card, 0.04f, 10, UI_WHITE);
        DrawRectangleRoundedLines(card, 0.04f, 10, LINE);
        DrawRectangleRec(imageBox, SOFT);

        if (clothes[i].pictureLoaded) {
            float scaleX = imageBox.width / clothes[i].picture.width;
            float scaleY = imageBox.height / clothes[i].picture.height;
            float scale = scaleX < scaleY ? scaleX : scaleY;
            float w = clothes[i].picture.width * scale;
            float h = clothes[i].picture.height * scale;
            Rectangle source = {0, 0, (float)clothes[i].picture.width,
                                (float)clothes[i].picture.height};
            Rectangle destination = {imageBox.x + (imageBox.width - w) / 2,
                                     imageBox.y + (imageBox.height - h) / 2, w, h};

            DrawTexturePro(clothes[i].picture, source, destination,
                           (Vector2){0, 0}, 0, UI_WHITE);
        } else {
            DrawText("IMAGE", (int)x + 100, (int)y + 68, 16, MUTED);
        }

        DrawText(clothes[i].name, (int)x + 10, (int)y + 162, 15, INK);
        DrawText(TextFormat("%s  |  %s", clothes[i].category, clothes[i].color),
                 (int)x + 10, (int)y + 181, 11, MUTED);

        if (PointInRect(GetMousePosition(), card) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            selectedItem = i;
            detailOpen = 1;
        }

        visibleIndex++;
    }
}

void ResetAddForm(void) {
    itemName[0] = '\0';
    itemColor[0] = '\0';
    strcpy(itemCategory, "Top");
    strcpy(itemOccasion, "Any");
}

void DrawTextField(Rectangle rect, const char *label, char *buffer,
                   int maxChars, int active) {
    DrawText(label, (int)rect.x, (int)rect.y - 22, 13, MUTED);
    DrawRectangleRounded(rect, 0.12f, 8, UI_WHITE);
    DrawRectangleRoundedLines(rect, 0.12f, 8, active ? INK : LINE);
    DrawText(buffer, (int)rect.x + 12, (int)rect.y + 12, 16, INK);

    if (active && IsKeyPressed(KEY_BACKSPACE)) {
        int length = (int)strlen(buffer);
        if (length > 0) buffer[length - 1] = '\0';
    }

    if (active) {
        int key = GetCharPressed();

        while (key > 0) {
            if (key >= 32 && key <= 125 &&
                strlen(buffer) < (size_t)(maxChars - 1)) {
                int length = (int)strlen(buffer);
                buffer[length] = (char)key;
                buffer[length + 1] = '\0';
            }
            key = GetCharPressed();
        }
    }
}

void DrawAddPanel(void) {
    static char pickedPath[PATH_LEN] = "";
    static int hasPicked = 0;
    static int nameActive = 0;
    static int colorActive = 0;

    Rectangle upload = {300, 215, 600, 112};
    int i;

    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0, 0, 0, 105});
    DrawRectangleRounded((Rectangle){250, 92, 700, 650}, 0.04f, 18,
                         (Color){31, 31, 31, 255});
    DrawRectangleRounded((Rectangle){570, 110, 60, 5}, 0.5f, 5,
                         (Color){170, 170, 170, 255});
    DrawText("Add to Closet", 505, 139, 25, UI_WHITE);
    DrawText("Upload a photo and describe your clothing item.",
             390, 177, 14, (Color){190, 190, 190, 255});

    DrawRectangleRounded(upload, 0.12f, 14, (Color){54, 54, 54, 255});
    DrawRectangleRoundedLines(upload, 0.12f, 14, (Color){95, 95, 95, 255});
    DrawText(hasPicked ? "Photo selected" : "+  Add with photos", 500, 242, 19, UI_WHITE);
    DrawText(hasPicked ? GetFileName(pickedPath) :
             "Choose one clothing item from your computer",
             390, 278, 13, (Color){190, 190, 190, 255});

    if (PointInRect(GetMousePosition(), upload) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (WearElseChooseImage(pickedPath, sizeof(pickedPath))) {
            hasPicked = 1;
        }
    }

    DrawText("PHOTO GUIDELINES", 300, 347, 12, (Color){220, 220, 220, 255});
    DrawText("Use the same plain background for all clothing photos.",
             300, 368, 12, (Color){180, 180, 180, 255});
    DrawText("WearElse keeps your original background.",
             300, 386, 12, (Color){180, 180, 180, 255});

    DrawTextField((Rectangle){300, 440, 285, 43}, "CLOTHING NAME",
                  itemName, TEXT_LEN, nameActive);
    DrawTextField((Rectangle){615, 440, 285, 43}, "COLOR",
                  itemColor, TEXT_LEN, colorActive);

    if (PointInRect(GetMousePosition(), (Rectangle){300, 440, 285, 43}) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        nameActive = 1;
        colorActive = 0;
    }

    if (PointInRect(GetMousePosition(), (Rectangle){615, 440, 285, 43}) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        colorActive = 1;
        nameActive = 0;
    }

    DrawText("CATEGORY", 300, 508, 12, (Color){220, 220, 220, 255});

    for (i = 0; i < 3; i++) {
        Rectangle rect = {300 + i * 205, 530, 190, 40};
        int active = strcmp(itemCategory, categories[i]) == 0;

        DrawRectangleRounded(rect, 0.5f, 12,
                             active ? UI_WHITE : (Color){65, 65, 65, 255});
        DrawText(categories[i],
                 (int)(rect.x + (rect.width - MeasureText(categories[i], 14)) / 2),
                 (int)rect.y + 12, 14, active ? INK : UI_WHITE);

        if (PointInRect(GetMousePosition(), rect) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            strcpy(itemCategory, categories[i]);
        }
    }

    DrawText("OCCASION", 300, 590, 12, (Color){220, 220, 220, 255});

    for (i = 0; i < 6; i++) {
        Rectangle rect = {300 + (i % 3) * 205, 610 + (i / 3) * 38, 190, 32};
        int active = SameText(itemOccasion, occasions[i]);

        DrawRectangleRounded(rect, 0.5f, 12,
                             active ? UI_WHITE : (Color){65, 65, 65, 255});
        DrawText(occasions[i],
                 (int)(rect.x + (rect.width - MeasureText(occasions[i], 13)) / 2),
                 (int)rect.y + 9, 13, active ? INK : UI_WHITE);

        if (PointInRect(GetMousePosition(), rect) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            strcpy(itemOccasion, occasions[i]);
        }
    }

    if (Button((Rectangle){300, 690, 285, 42}, "Cancel", 0)) {
        addPanelOpen = 0;
        ResetAddForm();
        hasPicked = 0;
        nameActive = 0;
        colorActive = 0;
    }

    if (Button((Rectangle){615, 690, 285, 42}, "Save to Closet", 1)) {
        if (!hasPicked) {
            SetStatus("Please select a clothing photo first.");
        } else if (strlen(itemName) == 0 || strlen(itemColor) == 0) {
            SetStatus("Please enter both a clothing name and color.");
        } else if (clothesCount >= MAX_CLOTHES) {
            SetStatus("Your closet has reached its 100-item limit.");
        } else {
            Clothing *item = &clothes[clothesCount];

            memset(item, 0, sizeof(Clothing));
            strcpy(item->name, itemName);
            strcpy(item->category, itemCategory);
            strcpy(item->color, itemColor);
            strcpy(item->occasion, itemOccasion);
            strcpy(item->imagePath, pickedPath);

            item->picture = LoadTexture(pickedPath);
            item->pictureLoaded = item->picture.id != 0;

            if (item->pictureLoaded == 0) {
                SetStatus("Could not load that image. Try another file.");
            } else {
                clothesCount++;
                SetStatus("Clothing item added to your closet.");
                addPanelOpen = 0;
                ResetAddForm();
                hasPicked = 0;
                nameActive = 0;
                colorActive = 0;
                currentPage = CLOSET;
            }
        }
    }
}

void DrawDetailPopup(void) {
    Clothing *item;
    Rectangle img;

    if (selectedItem < 0 || selectedItem >= clothesCount) {
        detailOpen = 0;
        return;
    }

    item = &clothes[selectedItem];

    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){0, 0, 0, 110});
    DrawRectangleRounded((Rectangle){350, 120, 500, 570}, 0.05f, 16, UI_WHITE);
    DrawText("CLOTHING DETAILS", 390, 150, 13, MUTED);

    img = (Rectangle){390, 185, 420, 300};
    DrawRectangleRec(img, SOFT);

    if (item->pictureLoaded) {
        float scaleX = img.width / item->picture.width;
        float scaleY = img.height / item->picture.height;
        float scale = scaleX < scaleY ? scaleX : scaleY;
        float w = item->picture.width * scale;
        float h = item->picture.height * scale;

        DrawTexturePro(item->picture,
                       (Rectangle){0, 0, (float)item->picture.width,
                                   (float)item->picture.height},
                       (Rectangle){img.x + (img.width - w) / 2,
                                   img.y + (img.height - h) / 2, w, h},
                       (Vector2){0, 0}, 0, UI_WHITE);
    }

    DrawText(item->name, 390, 510, 23, INK);
    DrawText(TextFormat("%s  |  %s  |  %s",
             item->category, item->color, item->occasion),
             390, 546, 14, MUTED);

    if (Button((Rectangle){390, 610, 190, 45}, "Close", 0)) {
        detailOpen = 0;
    }

    if (Button((Rectangle){600, 610, 210, 45}, "Remove Item", 1)) {
        int i;

        if (item->pictureLoaded) {
            UnloadTexture(item->picture);
        }

        for (i = selectedItem; i < clothesCount - 1; i++) {
            clothes[i] = clothes[i + 1];
        }

        clothesCount--;
        selectedItem = -1;
        detailOpen = 0;
        SetStatus("Clothing item removed.");
    }
}

int IsNeutral(const char *color) {
    if (strcmp(color, "Black") == 0 || strcmp(color, "UI_WHITE") == 0 ||
        strcmp(color, "Gray") == 0 || strcmp(color, "Grey") == 0 ||
        strcmp(color, "Beige") == 0 || strcmp(color, "Brown") == 0) {
        return 1;
    }
    return 0;
}

int IsDark(const char *color) {
    if (strcmp(color, "Black") == 0 || strcmp(color, "Blue") == 0 ||
        strcmp(color, "Navy") == 0 || strcmp(color, "Gray") == 0 ||
        strcmp(color, "Grey") == 0 || strcmp(color, "Brown") == 0) {
        return 1;
    }
    return 0;
}

int IsLight(const char *color) {
    if (strcmp(color, "UI_WHITE") == 0 || strcmp(color, "Beige") == 0 ||
        strcmp(color, "Cream") == 0 || strcmp(color, "Light Gray") == 0 ||
        strcmp(color, "Light Blue") == 0) {
        return 1;
    }
    return 0;
}

int SameText(const char *first, const char *second) {
    int i = 0;

   while (first[i] != '\0' && second[i] != '\0') {
        if (tolower((unsigned char)first[i]) !=
            tolower((unsigned char)second[i])) {
            return 0;
        }
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

int ColorMatch(const char *top, const char *bottom, const char *shoes, int scheme) {
    if (scheme == 0) return 1;

    if (scheme == 1) {
        return IsNeutral(top) && IsNeutral(bottom) && IsNeutral(shoes);
    }

    if (scheme == 2) {
        return SameText(top, bottom) && SameText(top, shoes);
    }

    if (scheme == 3) {
        return IsDark(top) && IsDark(bottom) && IsDark(shoes);
    }

    if (scheme == 4) {
        return IsLight(top) && IsLight(bottom) && IsLight(shoes);
    }

    return 0;
}

int HasSelectedOccasion(void) {
    int i;

    for (i = 0; i < 5; i++) {
        if (selectedOccasions[i] == 1) return 1;
    }

    return 0;
}

int OccasionMatch(const char *itemOccasion) {
    int i;

    if (SameText(itemOccasion, "Any")) {
        return 1;
    }

    for (i = 0; i < 5; i++) {
        if (selectedOccasions[i] == 1 &&
            SameText(itemOccasion, occasions[i])) {
            return 1;
        }
    }

    return 0;
}

void DrawOutfitPage(void) {
    static int topIndex = -1;
    static int bottomIndex = -1;
    static int shoeIndex = -1;
    static int generated = 0;

    int i;

    DrawText("OUTFIT GENERATOR", 70, 112, 27, INK);
    DrawText("Select one or more occasions and a color scheme.", 70, 148, 15, MUTED);

    DrawText("OCCASIONS (SELECT MULTIPLE)", 70, 205, 13, MUTED);

    for (i = 0; i < 5; i++) {
        Rectangle rect = {70 + i * 125, 230, 112, 40};

        DrawRectangleRounded(rect, 0.5f, 14,
                             selectedOccasions[i] ? INK : UI_WHITE);

        if (!selectedOccasions[i]) {
            DrawRectangleRoundedLines(rect, 0.5f, 14, LINE);
        }

        DrawText(occasions[i],
                 (int)(rect.x + (rect.width - MeasureText(occasions[i], 13)) / 2),
                 (int)rect.y + 13, 13,
                 selectedOccasions[i] ? UI_WHITE : INK);

        if (PointInRect(GetMousePosition(), rect) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            selectedOccasions[i] = !selectedOccasions[i];
            generated = 0;
        }
    }

    DrawText("COLOR SCHEME", 70, 300, 13, MUTED);

    for (i = 0; i < 5; i++) {
        Rectangle rect = {70 + i * 175, 325, 160, 40};

        DrawRectangleRounded(rect, 0.5f, 14,
                             selectedColorScheme == i ? INK : UI_WHITE);

        if (selectedColorScheme != i) {
            DrawRectangleRoundedLines(rect, 0.5f, 14, LINE);
        }

        DrawText(colorSchemes[i],
                 (int)(rect.x + (rect.width - MeasureText(colorSchemes[i], 12)) / 2),
                 (int)rect.y + 14, 12,
                 selectedColorScheme == i ? UI_WHITE : INK);

        if (PointInRect(GetMousePosition(), rect) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            selectedColorScheme = i;
            generated = 0;
        }
    }

    if (Button((Rectangle){70, 395, 260, 48}, "Generate One Outfit", 1)) {
        int validCount = 0;

        topIndex = -1;
        bottomIndex = -1;
        shoeIndex = -1;

        if (!HasSelectedOccasion()) {
            SetStatus("Please select at least one occasion.");
        } else {
            for (int t = 0; t < clothesCount; t++) {
                if (strcmp(clothes[t].category, "Top") != 0) continue;
                if (!OccasionMatch(clothes[t].occasion)) continue;

                for (int b = 0; b < clothesCount; b++) {
                    if (strcmp(clothes[b].category, "Bottom") != 0) continue;
                    if (!OccasionMatch(clothes[b].occasion)) continue;

                    for (int s = 0; s < clothesCount; s++) {
                        if (strcmp(clothes[s].category, "Footwear") != 0) continue;
                        if (!OccasionMatch(clothes[s].occasion)) continue;

                        if (ColorMatch(clothes[t].color, clothes[b].color,
                                       clothes[s].color, selectedColorScheme)) {
                            validCount++;

                            if (GetRandomValue(1, validCount) == 1) {
                                topIndex = t;
                                bottomIndex = b;
                                shoeIndex = s;
                            }
                        }
                    }
                }
            }

            generated = validCount > 0;

            if (generated) {
                SetStatus("One outfit has been generated.");
            } else {
                SetStatus("No matching outfit found. Try other preferences.");
            }
        }
    }

    if (generated && topIndex >= 0 && bottomIndex >= 0 && shoeIndex >= 0) {
        int ids[3] = {topIndex, bottomIndex, shoeIndex};
        char labels[3][20] = {"TOP", "BOTTOM", "FOOTWEAR"};

        for (i = 0; i < 3; i++) {
            Clothing *item = &clothes[ids[i]];
            float x = 70 + i * 275;
            Rectangle card = {x, 475, 250, 205};
            Rectangle img = {x + 8, 483, 234, 145};

            DrawRectangleRounded(card, 0.04f, 10, UI_WHITE);
            DrawRectangleRoundedLines(card, 0.04f, 10, LINE);
            DrawRectangleRec(img, SOFT);

            if (item->pictureLoaded) {
                float scaleX = img.width / item->picture.width;
                float scaleY = img.height / item->picture.height;
                float scale = scaleX < scaleY ? scaleX : scaleY;
                float w = item->picture.width * scale;
                float h = item->picture.height * scale;

                DrawTexturePro(item->picture,
                               (Rectangle){0, 0, (float)item->picture.width,
                                           (float)item->picture.height},
                               (Rectangle){img.x + (img.width - w) / 2,
                                           img.y + (img.height - h) / 2, w, h},
                               (Vector2){0, 0}, 0, UI_WHITE);
            }

            DrawText(labels[i], (int)x + 10, 635, 10, MUTED);
            DrawText(item->name, (int)x + 10, 652, 14, INK);
            DrawText(item->color, (int)x + 10, 670, 11, MUTED);
        }
    } else {
        DrawText("Your generated outfit will appear here.", 70, 520, 17, MUTED);
    }
}

void DrawHomePage(void) {
    DrawText("YOUR PERSONAL DIGITAL WARDROBE", 70, 115, 13, MUTED);

    if (clothesCount == 0) {
        DrawEmptyCloset();
    } else {
        DrawText("Welcome back.", 70, 170, 30, INK);
        DrawText(TextFormat("You currently have %d clothing items in your closet.",
                 clothesCount), 70, 215, 16, MUTED);

        if (Button((Rectangle){70, 270, 240, 50}, "Open My Closet", 1)) {
            currentPage = CLOSET;
        }

        if (Button((Rectangle){330, 270, 240, 50}, "Generate an Outfit", 0)) {
            currentPage = OUTFITS;
        }
    }
}

void DrawProfilePage(void) {
    DrawText("PROFILE", 70, 112, 27, INK);
    DrawText("WEARELSE", 70, 175, 22, INK);
    DrawText("A console-to-2D wardrobe management project.", 70, 210, 15, MUTED);
    DrawText(TextFormat("Clothing items in this session: %d / %d",
             clothesCount, MAX_CLOTHES), 70, 255, 15, MUTED);
    DrawText("Photo backgrounds are preserved.", 70, 290, 14, MUTED);
}

int main(void) {
    int i;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "WearElse - Your Digital Closet");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (statusTimer > 0) {
            statusTimer = statusTimer - GetFrameTime();
        }

        BeginDrawing();
        ClearBackground(BG);
        DrawTopBar();

        if (currentPage == HOME) {
            DrawHomePage();
        } else if (currentPage == CLOSET) {
            DrawClothingGrid();
        } else if (currentPage == OUTFITS) {
            DrawOutfitPage();
        } else if (currentPage == PROFILE) {
            DrawProfilePage();
        }

        DrawBottomNav();

        if (addPanelOpen) DrawAddPanel();
        if (detailOpen) DrawDetailPopup();

        if (statusTimer > 0) {
            int width = MeasureText(statusMessage, 14);
            DrawRectangleRounded(
                (Rectangle){(SCREEN_W - width) / 2.0f - 24, 685, width + 48, 34},
                0.5f, 12, INK);
            DrawText(statusMessage, (SCREEN_W - width) / 2, 695, 14, UI_WHITE);
        }

        EndDrawing();
    }

    for (i = 0; i < clothesCount; i++) {
        if (clothes[i].pictureLoaded) {
            UnloadTexture(clothes[i].picture);
        }
    }

        CloseWindow();
    return 0;
}


