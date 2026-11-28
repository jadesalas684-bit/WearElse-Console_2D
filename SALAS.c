static bool Button(Rectangle r, const char *label, bool dark) {
    Vector2 mouse = GetMousePosition();
    bool hover = PointInRect(mouse, r);
    Color fill = dark ? INK : W_COLOR;
    Color text = dark ? W_COLOR : INK;

    if (hover) fill = dark ? (Color){ 55, 55, 55, 255 } : SOFT;

    DrawRectangleRounded(r, 0.5f, 18, fill);
    if (!dark) DrawRectangleRoundedLines(r, 0.5f, 18, LINE);
    int tw = MeasureText(label, 17);
    DrawText(label, (int)(r.x + (r.width - tw)/2), (int)(r.y + (r.height - 17)/2), 17, text);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void DrawTopBar(void) {
    DrawRectangle(0, 0, SCREEN_W, 74, W_COLOR);
    DrawLine(0, 73, SCREEN_W, 73, LINE);
    DrawText("WEARELSE", 42, 24, 25, INK);
    DrawText("YOUR DIGITAL CLOSET", 190, 31, 11, MUTED);

    DrawText("A simpler way to organize what you wear.", 760, 30, 13, MUTED);
}

static void DrawBottomNav(void) {
    Rectangle nav = { 310, 738, 580, 60 };
    DrawRectangleRounded(nav, 0.5f, 24, W_COLOR);
    DrawRectangleRoundedLines(nav, 0.5f, 24, (Color){ 238, 236, 233, 255 });

    const char *labels[] = { "Home", "Closet", "Outfits", "Profile" };
    int xPositions[] = { 355, 485, 625, 765 };

    for (int i = 0; i < 4; i++) {
        Rectangle hit = { (float)xPositions[i] - 12, 745, 112, 46 };
        bool active = currentPage == (Page)i;
        if (active) DrawRectangleRounded(hit, 0.5f, 18, (Color){ 232, 232, 232, 255 });

        int tw = MeasureText(labels[i], 14);
        DrawText(labels[i], xPositions[i] + (88 - tw)/2 - 12, 760, 14, active ? INK : MUTED);

        if (PointInRect(GetMousePosition(), hit) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            currentPage = (Page)i;
            addPanelOpen = false;
            detailOpen = false;
        }
    }

    Rectangle plus = { 914, 738, 62, 62 };
    DrawCircle(945, 769, 31, INK);
    DrawText("+", 934, 748, 38, W_COLOR);
    if (PointInRect(GetMousePosition(), plus) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        addPanelOpen = true;
        detailOpen = false;
    }
}

static void DrawEmptyCloset(void) {
    DrawRectangleRounded((Rectangle){ 490, 170, 220, 230 }, 0.08f, 12, (Color){ 239, 238, 235, 255 });
    DrawRectangleRounded((Rectangle){ 525, 195, 150, 185 }, 0.05f, 8, (Color){ 220, 219, 215, 255 });
    DrawRectangleRoundedLines((Rectangle){ 525, 195, 150, 185 }, 0.05f, 8, (Color){ 195, 193, 188, 255 });
    DrawLine(600, 195, 600, 380, (Color){ 195, 193, 188, 255 });
    DrawLine(525, 285, 675, 285, (Color){ 195, 193, 188, 255 });

    const char *welcome = "Welcome to WearElse";
    DrawText(welcome, (SCREEN_W - MeasureText(welcome, 29))/2, 445, 29, INK);
    const char *sub = "Your closet is empty. Add your favorite pieces to get started.";
    DrawText(sub, (SCREEN_W - MeasureText(sub, 17))/2, 493, 17, MUTED);

    if (Button((Rectangle){ 170, 550, 860, 58 }, "+   Add to Closet", true)) {
        addPanelOpen = true;
    }

    DrawText("TIP: Use the same plain background for all clothing photos for a consistent closet.",
             286, 635, 14, MUTED);
}

static void DrawClothingGrid(void) {
    DrawText("MY CLOSET", 70, 112, 27, INK);
    DrawText("Your uploaded clothing pieces, all in one place.", 70, 148, 15, MUTED);

    Rectangle filters[] = {
        { 70, 190, 88, 38 }, { 168, 190, 88, 38 },
        { 266, 190, 105, 38 }, { 381, 190, 112, 38 }
    };
    const char *filterNames[] = { "All", "Tops", "Bottoms", "Footwear" };

    for (int i = 0; i < 4; i++) {
        bool active = categoryChoice == i;
        DrawRectangleRounded(filters[i], 0.5f, 16, active ? INK : W_COLOR);
        if (!active) DrawRectangleRoundedLines(filters[i], 0.5f, 16, LINE);
        int tw = MeasureText(filterNames[i], 14);
        DrawText(filterNames[i], (int)(filters[i].x + (filters[i].width - tw)/2),
                 (int)(filters[i].y + 11), 14, active ? W_COLOR : INK);

        if (PointInRect(GetMousePosition(), filters[i]) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) categoryChoice = i;
    }

    if (clothesCount == 0) {
        DrawText("No clothing items in this category yet.", 70, 285, 18, MUTED);
        if (Button((Rectangle){ 70, 330, 220, 48 }, "+ Add Clothing", true)) addPanelOpen = true;
        return;
    }

    int visibleIndex = 0;
    for (int i = 0; i < clothesCount; i++) {
        bool show = categoryChoice == 0 ||
            (categoryChoice == 1 && strcmp(clothes[i].category, "Top") == 0) ||
            (categoryChoice == 2 && strcmp(clothes[i].category, "Bottom") == 0) ||
            (categoryChoice == 3 && strcmp(clothes[i].category, "Footwear") == 0);
        if (!show) continue;

        int col = visibleIndex % 4;
        int row = visibleIndex / 4;
        float x = 70 + col * 270;
        float y = 250 + row * 220;
        Rectangle card = { x, y, 250, 200 };

        DrawRectangleRounded(card, 0.04f, 10, W_COLOR);
        DrawRectangleRoundedLines(card, 0.04f, 10, LINE);

        Rectangle imageBox = { x + 8, y + 8, 234, 145 };
        DrawRectangleRec(imageBox, SOFT);

        if (clothes[i].textureLoaded) {
            float scale = fminf(imageBox.width/clothes[i].texture.width,
                                imageBox.height/clothes[i].texture.height);
            float w = clothes[i].texture.width * scale;
            float h = clothes[i].texture.height * scale;
            Rectangle src = { 0, 0, (float)clothes[i].texture.width, (float)clothes[i].texture.height };
            Rectangle dst = { imageBox.x + (imageBox.width-w)/2,
                              imageBox.y + (imageBox.height-h)/2, w, h };
            DrawTexturePro(clothes[i].texture, src, dst, (Vector2){0,0}, 0, W_COLOR);
        } else {
            DrawText("IMAGE", (int)x + 100, (int)y + 68, 16, MUTED);
        }

        DrawText(clothes[i].name, (int)x + 10, (int)y + 162, 15, INK);
        DrawText(TextFormat("%s  |  %s", clothes[i].category, clothes[i].color),
                 (int)x + 10, (int)y + 181, 11, MUTED);

        if (PointInRect(GetMousePosition(), card) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            selectedItem = i;
            detailOpen = true;
        }

        visibleIndex++;
    }
}

static void DrawTextField(Rectangle r, const char *label, char *buffer, int maxChars, bool active) {
    DrawText(label, (int)r.x, (int)r.y - 22, 13, MUTED);
    DrawRectangleRounded(r, 0.12f, 8, W_COLOR);
    DrawRectangleRoundedLines(r, 0.12f, 8, active ? INK : LINE);
    DrawText(buffer, (int)r.x + 12, (int)r.y + 12, 16, INK);

    if (active && IsKeyPressed(KEY_BACKSPACE)) {
        int len = (int)strlen(buffer);
        if (len > 0) buffer[len - 1] = '\0';
    }

    if (active) {
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 125 && strlen(buffer) < (size_t)(maxChars - 1)) {
                int len = (int)strlen(buffer);
                buffer[len] = (char)key;
                buffer[len + 1] = '\0';
            }
            key = GetCharPressed();
        }
    }
}

static void DrawAddPanel(void) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){ 0, 0, 0, 105 });

    Rectangle panel = { 250, 92, 700, 650 };
    DrawRectangleRounded(panel, 0.04f, 18, (Color){ 31, 31, 31, 255 });

    DrawRectangleRounded((Rectangle){ 570, 110, 60, 5 }, 0.5f, 5, (Color){ 170, 170, 170, 255 });
    DrawText("Add to Closet", 505, 139, 25, W_COLOR);
    DrawText("Upload a photo and describe your clothing item.", 390, 177, 14, (Color){ 190, 190, 190, 255 });

    static char pickedPath[PATH_LEN] = "";
    static bool hasPicked = false;
    static bool nameActive = false;
    static bool colorActive = false;

    Rectangle upload = { 300, 215, 600, 112 };
    DrawRectangleRounded(upload, 0.12f, 14, (Color){ 54, 54, 54, 255 });
    DrawRectangleRoundedLines(upload, 0.12f, 14, (Color){ 95, 95, 95, 255 });
    DrawText(hasPicked ? "Photo selected" : "+  Add with photos", 500, 242, 19, W_COLOR);
    DrawText(hasPicked ? GetFileName(pickedPath) : "Choose one clothing item from your computer",
             390, 278, 13, (Color){ 190, 190, 190, 255 });

    if (PointInRect(GetMousePosition(), upload) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (OpenImagePicker(pickedPath, sizeof(pickedPath))) hasPicked = true;
    }

    DrawText("PHOTO GUIDELINES", 300, 347, 12, (Color){ 220, 220, 220, 255 });
    DrawText("Use the same plain background for all clothing photos. WearElse keeps",
             300, 368, 12, (Color){ 180, 180, 180, 255 });
    DrawText("your original background and does not remove or edit it.", 300, 386, 12,
             (Color){ 180, 180, 180, 255 });

    DrawTextField((Rectangle){ 300, 440, 285, 43 }, "CLOTHING NAME", itemName, TEXT_LEN, nameActive);
    DrawTextField((Rectangle){ 615, 440, 285, 43 }, "COLOR", itemColor, TEXT_LEN, colorActive);

    if (PointInRect(GetMousePosition(), (Rectangle){300,440,285,43}) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        nameActive = true; colorActive = false;
    }
    if (PointInRect(GetMousePosition(), (Rectangle){615,440,285,43}) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        colorActive = true; nameActive = false;
    }

    DrawText("CATEGORY", 300, 508, 12, (Color){ 220, 220, 220, 255 });
    for (int i = 0; i < 3; i++) {
        Rectangle r = { 300 + i*205, 530, 190, 40 };
        bool active = strcmp(itemCategory, categories[i]) == 0;
        DrawRectangleRounded(r, 0.5f, 12, active ? W_COLOR : (Color){ 65, 65, 65, 255 });
        int tw = MeasureText(categories[i], 14);
        DrawText(categories[i], (int)(r.x + (r.width-tw)/2), (int)r.y+12, 14,
                 active ? INK : W_COLOR);
        if (PointInRect(GetMousePosition(), r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            strcpy(itemCategory, categories[i]);
        }
    }

    DrawText("OCCASION", 300, 590, 12, (Color){ 220, 220, 220, 255 });
    for (int i = 0; i < 6; i++) {
        Rectangle r = { 300 + (i%3)*205, 610 + (i/3)*38, 190, 32 };
        bool active = strcmp(itemOccasion, occasions[i]) == 0;
        DrawRectangleRounded(r, 0.5f, 12, active ? W_COLOR : (Color){ 65, 65, 65, 255 });
        int tw = MeasureText(occasions[i], 13);
        DrawText(occasions[i], (int)(r.x+(r.width-tw)/2), (int)r.y+9, 13,
                 active ? INK : W_COLOR);
        if (PointInRect(GetMousePosition(), r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            strcpy(itemOccasion, occasions[i]);
        }
    }

    if (Button((Rectangle){ 300, 690, 285, 42 }, "Cancel", false)) {
        addPanelOpen = false;
        ResetAddForm();
        hasPicked = false;
        nameActive = colorActive = false;
    }

    if (Button((Rectangle){ 615, 690, 285, 42 }, "Save to Closet", true)) {
        if (!hasPicked) SetStatus("Please select a clothing photo first.");
        else if (strlen(itemName) == 0 || strlen(itemColor) == 0)
            SetStatus("Please enter both a clothing name and color.");
        else if (clothesCount >= MAX_CLOTHES)
            SetStatus("Your closet has reached its 100-item limit.");
        else {
            Clothing *item = &clothes[clothesCount];
            memset(item, 0, sizeof(*item));
            snprintf(item->name, sizeof(item->name), "%s", itemName);
            snprintf(item->category, sizeof(item->category), "%s", itemCategory);
            snprintf(item->color, sizeof(item->color), "%s", itemColor);
            snprintf(item->occasion, sizeof(item->occasion), "%s", itemOccasion);
            snprintf(item->imagePath, sizeof(item->imagePath), "%s", pickedPath);
            item->texture = LoadTexture(pickedPath);
            item->textureLoaded = item->texture.id != 0;

            if (!item->textureLoaded) {
                SetStatus("Could not load that image. Try another file.");
            } else {
                clothesCount++;
                SetStatus("Clothing item added to your closet.");
                addPanelOpen = false;
                ResetAddForm();
                hasPicked = false;
                nameActive = colorActive = false;
                currentPage = PAGE_CLOSET;
            }
        }
    }
}

static void DrawDetailPopup(void) {
    if (selectedItem < 0 || selectedItem >= clothesCount) {
        detailOpen = false;
        return;
    }

    Clothing *item = &clothes[selectedItem];
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, (Color){ 0, 0, 0, 110 });
    Rectangle panel = { 350, 120, 500, 570 };
    DrawRectangleRounded(panel, 0.05f, 16, W_COLOR);
    DrawText("CLOTHING DETAILS", 390, 150, 13, MUTED);

    Rectangle img = { 390, 185, 420, 300 };
    DrawRectangleRec(img, SOFT);
    if (item->textureLoaded) {
        float scale = fminf(img.width/item->texture.width, img.height/item->texture.height);
        float w = item->texture.width*scale;
        float h = item->texture.height*scale;
        DrawTexturePro(item->texture,
            (Rectangle){0,0,(float)item->texture.width,(float)item->texture.height},
            (Rectangle){img.x+(img.width-w)/2,img.y+(img.height-h)/2,w,h},
            (Vector2){0,0},0,W_COLOR);
    }

    DrawText(item->name, 390, 510, 23, INK);
    DrawText(TextFormat("%s  |  %s  |  %s", item->category, item->color, item->occasion),
             390, 546, 14, MUTED);

    if (Button((Rectangle){390, 610, 190, 45}, "Close", false)) detailOpen = false;
    if (Button((Rectangle){600, 610, 210, 45}, "Remove Item", true)) {
        UnloadTexture(item->texture);
        for (int i = selectedItem; i < clothesCount - 1; i++) clothes[i] = clothes[i+1];
        clothesCount--;
        selectedItem = -1;
        detailOpen = false;
        SetStatus("Clothing item removed.");
    }
}

static void DrawOutfitPage(void) {
    static int occasionIndex = 1;
    static int schemeIndex = 0;
    static int topIndex = -1, bottomIndex = -1, shoeIndex = -1;
    static bool generated = false;

    DrawText("OUTFIT GENERATOR", 70, 112, 27, INK);
    DrawText("Choose your preferences and generate one outfit.", 70, 148, 15, MUTED);

    DrawText("OCCASION", 70, 205, 13, MUTED);
    for (int i = 0; i < 5; i++) {
        Rectangle r = { 70 + i*125, 230, 112, 40 };
        bool active = occasionIndex == i;
        DrawRectangleRounded(r, 0.5f, 14, active ? INK : W_COLOR);
        if (!active) DrawRectangleRoundedLines(r, 0.5f, 14, LINE);
        int tw = MeasureText(occasions[i], 13);
        DrawText(occasions[i], (int)(r.x+(r.width-tw)/2), (int)r.y+13, 13, active ? W_COLOR : INK);
        if (PointInRect(GetMousePosition(),r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            occasionIndex = i; generated = false;
        }
    }

    DrawText("COLOR SCHEME", 70, 300, 13, MUTED);
    for (int i = 0; i < 5; i++) {
        Rectangle r = { 70 + i*175, 325, 160, 40 };
        bool active = schemeIndex == i;
        DrawRectangleRounded(r, 0.5f, 14, active ? INK : W_COLOR);
        if (!active) DrawRectangleRoundedLines(r, 0.5f, 14, LINE);
        int tw = MeasureText(colorSchemes[i], 12);
        DrawText(colorSchemes[i], (int)(r.x+(r.width-tw)/2), (int)r.y+14, 12, active ? W_COLOR : INK);
        if (PointInRect(GetMousePosition(),r) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            schemeIndex = i; generated = false;
        }
    }

    if (generated && topIndex >= 0 && bottomIndex >= 0 && shoeIndex >= 0) {
        int ids[] = { topIndex, bottomIndex, shoeIndex };
        const char *labels[] = { "TOP", "BOTTOM", "FOOTWEAR" };
        for (int i = 0; i < 3; i++) {
            Clothing *c = &clothes[ids[i]];
            float x = 70 + i*275;
            Rectangle card = { x, 475, 250, 205 };
            DrawRectangleRounded(card, 0.04f, 10, W_COLOR);
            DrawRectangleRoundedLines(card, 0.04f, 10, LINE);
            Rectangle img = { x+8, 483, 234, 145 };
            DrawRectangleRec(img, SOFT);
            if (c->textureLoaded) {
                float scale = fminf(img.width/c->texture.width,img.height/c->texture.height);
                float w=c->texture.width*scale, h=c->texture.height*scale;
                DrawTexturePro(c->texture,(Rectangle){0,0,(float)c->texture.width,(float)c->texture.height},
                    (Rectangle){img.x+(img.width-w)/2,img.y+(img.height-h)/2,w,h},(Vector2){0,0},0,W_COLOR);
            }
            DrawText(labels[i],(int)x+10,635,10,MUTED);
            DrawText(c->name,(int)x+10,652,14,INK);
            DrawText(c->color,(int)x+10,670,11,MUTED);
        }
    } else {
        DrawText("Your generated outfit will appear here.", 70, 520, 17, MUTED);
    }
}
