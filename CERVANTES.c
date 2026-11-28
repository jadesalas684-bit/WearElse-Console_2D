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

typedef struct {
    char name[TEXT_LEN];
    char category[20];
    char color[TEXT_LEN];
    char occasion[TEXT_LEN];
    char imagePath[PATH_LEN];
    Texture2D texture;
    bool textureLoaded;
} Clothing;

typedef enum {
    PAGE_HOME = 0,
    PAGE_CLOSET,
    PAGE_OUTFITS,
    PAGE_PROFILE
} Page;

static Clothing clothes[MAX_CLOTHES];
static int clothesCount = 0;
static Page currentPage = PAGE_HOME;

static bool addPanelOpen = false;
static bool detailOpen = false;
static int selectedItem = -1;
static int categoryChoice = 0;
static int occasionChoice = 5;
static int colorSchemeChoice = 0;

static char itemName[TEXT_LEN] = "";
static char itemColor[TEXT_LEN] = "";
static char itemCategory[20] = "Top";
static char itemOccasion[TEXT_LEN] = "Any";
static char statusMessage[160] = "Your wardrobe is ready.";
static float statusTimer = 3.0f;

static const char *categories[] = { "Top", "Bottom", "Footwear" };
static const char *occasions[] = { "School", "Casual", "Formal", "Outdoor", "Party", "Any" };
static const char *colorSchemes[] = {
    "Any Color", "Neutral", "Monochromatic", "Dark Tones", "Light Tones"
};

static Color BG = { 250, 249, 247, 255 };
static Color INK = { 25, 25, 25, 255 };
static Color MUTED = { 125, 125, 125, 255 };
static Color LINE = { 232, 230, 226, 255 };
static Color SOFT = { 242, 241, 238, 255 };
static Color W_COLOR = { 255, 255, 255, 255 };

static bool PointInRect(Vector2 p, Rectangle r) {
    return CheckCollisionPointRec(p, r);
}

static void SetStatus(const char *message) {
    snprintf(statusMessage, sizeof(statusMessage), "%s", message);
    statusTimer = 3.5f;
}

/* Implemented separately in file_picker.c to avoid Windows/Raylib name conflicts. */
extern int WearElseChooseImage(char *outPath, int outSize);

static bool OpenImagePicker(char *outPath, int outSize) {
    return WearElseChooseImage(outPath, outSize) != 0;
}

static void ResetAddForm(void) {
    itemName[0] = '\0';
    itemColor[0] = '\0';
    strcpy(itemCategory, "Top");
    strcpy(itemOccasion, "Any");
}

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_W, SCREEN_H, "WearElse - Your Digital Closet");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (statusTimer > 0) statusTimer -= GetFrameTime();

        BeginDrawing();
        ClearBackground(BG);
        DrawTopBar();

        if (currentPage == PAGE_HOME) {
            DrawText("YOUR PERSONAL DIGITAL WARDROBE", 70, 115, 13, MUTED);
            if (clothesCount == 0) {
                DrawEmptyCloset();
            } else {
                DrawText("Welcome back.", 70, 170, 30, INK);
                DrawText(TextFormat("You currently have %d clothing items in your closet.", clothesCount),
                         70, 215, 16, MUTED);
                if (Button((Rectangle){70,270,240,50},"Open My Closet",true)) currentPage = PAGE_CLOSET;
                if (Button((Rectangle){330,270,240,50},"Generate an Outfit",false)) currentPage = PAGE_OUTFITS;
            }
        } else if (currentPage == PAGE_CLOSET) {
            DrawClothingGrid();
        } else if (currentPage == PAGE_OUTFITS) {
            DrawOutfitPage();
        } else {
            DrawText("PROFILE", 70, 112, 27, INK);
            DrawText("WEARELSE", 70, 175, 22, INK);
            DrawText("A console-to-2D wardrobe management project.", 70, 210, 15, MUTED);
            DrawText(TextFormat("Clothing items in this session: %d / %d", clothesCount, MAX_CLOTHES),
                     70, 255, 15, MUTED);
            DrawText("Photo backgrounds are preserved. No AI background removal is used.", 70, 290, 14, MUTED);
        }

        DrawBottomNav();

        if (addPanelOpen) DrawAddPanel();
        if (detailOpen) DrawDetailPopup();

        if (statusTimer > 0) {
            int w = MeasureText(statusMessage, 14);
            DrawRectangleRounded((Rectangle){(SCREEN_W-w)/2.0f-24, 685, w+48, 34},
                                 0.5f, 12, INK);
            DrawText(statusMessage, (SCREEN_W-w)/2, 695, 14, W_COLOR);
        }

        EndDrawing();
    }

    for (int i = 0; i < clothesCount; i++) {
        if (clothes[i].textureLoaded) UnloadTexture(clothes[i].texture);
    }

    CloseWindow();
 return 0;
}
