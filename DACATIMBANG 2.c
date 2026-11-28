if (Button((Rectangle){ 70, 395, 260, 48 }, "Generate One Outfit", true)) {
        topIndex = bottomIndex = shoeIndex = -1;
        int validCount = 0;
        for (int t = 0; t < clothesCount; t++) {
            if (strcmp(clothes[t].category,"Top") != 0) continue;
            if (!Same(clothes[t].occasion,"Any") && !Same(clothes[t].occasion,occasions[occasionIndex])) continue;
            for (int b = 0; b < clothesCount; b++) {
                if (strcmp(clothes[b].category,"Bottom") != 0) continue;
                if (!Same(clothes[b].occasion,"Any") && !Same(clothes[b].occasion,occasions[occasionIndex])) continue;
                for (int s = 0; s < clothesCount; s++) {
                    if (strcmp(clothes[s].category,"Footwear") != 0) continue;
                    if (!Same(clothes[s].occasion,"Any") && !Same(clothes[s].occasion,occasions[occasionIndex])) continue;
                    if (ColorMatch(clothes[t].color,clothes[b].color,clothes[s].color,schemeIndex)) {
                        validCount++;
                        if (GetRandomValue(1,validCount) == 1) {
                            topIndex=t; bottomIndex=b; shoeIndex=s;
                        }
                    }
                }
            }
        }
        generated = validCount > 0;
        SetStatus(generated ? "One outfit has been generated." : "No matching outfit found. Try other preferences.");
    }
