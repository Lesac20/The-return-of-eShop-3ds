#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>
#include <string.h>

#define SCREEN_W 400.0f
#define SCREEN_H 240.0f
#define BOTTOM_W 320.0f
#define CATEGORY_COUNT 7

static C3D_RenderTarget *topTarget;
static C3D_RenderTarget *bottomTarget;
static C2D_TextBuf textBuf;

static const char *categories[CATEGORY_COUNT] = {
    "Nouveautes Revival",
    "Populaires",
    "Categories",
    "Homebrews",
    "Recherche",
    "Recommandations",
    "Favoris"
};

static const char *categoryInfo[CATEGORY_COUNT] = {
    "Les dernieres fiches ajoutees au catalogue.",
    "Les jeux et applications les plus consultes.",
    "Explore le catalogue par genre.",
    "Une selection de logiciels homebrew.",
    "La recherche en ligne sera ajoutee plus tard.",
    "Des idees a decouvrir prochainement.",
    "Tes elements favoris seront affiches ici."
};

static C2D_Text titleText;
static C2D_Text subtitleText;
static C2D_Text categoryText[CATEGORY_COUNT];
static C2D_Text statusText;
static C2D_Text itemOne;
static C2D_Text itemTwo;
static C2D_Text itemThree;
static C2D_Text touchHint;

static int selectedCategory = 0;
static bool showInfo = false;

static u32 rgba(u8 r, u8 g, u8 b, u8 a)
{
    return C2D_Color32(r, g, b, a);
}

static void parseText(C2D_Text *text, const char *value)
{
    C2D_TextParse(text, textBuf, value);
    C2D_TextOptimize(text);
}

static void drawText(const C2D_Text *text, float x, float y,
                     float scale, u32 color)
{
    C2D_DrawText(text, C2D_WithColor, x, y, 0.5f,
                 scale, scale, color);
}

static void initText(void)
{
    textBuf = C2D_TextBufNew(8192);

    parseText(&titleText, "THE RETURN OF ESHOP");
    parseText(&subtitleText, "Le revival de la Nintendo 3DS");
    parseText(&statusText, "PROTOTYPE 0.2  |  CATALOGUE DEMO");
    parseText(&itemOne, "Catalogue en preparation");
    parseText(&itemTwo, "Les fiches de jeux arriveront ici");
    parseText(&itemThree, "Connexion serveur non configuree");
    parseText(&touchHint, "TOUCHE une rubrique ou utilise la croix");

    for (int i = 0; i < CATEGORY_COUNT; i++)
        parseText(&categoryText[i], categories[i]);
}

static void drawTopScreen(void)
{
    C2D_TargetClear(topTarget, rgba(20, 42, 91, 255));
    C2D_SceneBegin(topTarget);

    /* Bandeau */
    C2D_DrawRectSolid(0, 0, 0.1f, SCREEN_W, 48, rgba(10, 25, 59, 255));
    C2D_DrawRectSolid(16, 14, 0.2f, 30, 22, rgba(65, 155, 238, 255));
    C2D_DrawRectSolid(22, 8, 0.2f, 18, 8, rgba(65, 155, 238, 255));

    drawText(&titleText, 58, 12, 0.58f, rgba(255, 255, 255, 255));
    drawText(&subtitleText, 20, 65, 0.48f, rgba(192, 220, 255, 255));

    /* Panneau principal */
    C2D_DrawRectSolid(18, 94, 0.1f, 364, 112, rgba(245, 249, 255, 255));
    C2D_DrawRectSolid(18, 94, 0.2f, 7, 112, rgba(54, 145, 232, 255));

    drawText(&categoryText[selectedCategory], 38, 108, 0.62f,
             rgba(20, 50, 100, 255));

    if (showInfo) {
        /* Le texte d'information est volontairement court pour l'ecran 3DS. */
        C2D_DrawRectSolid(30, 140, 0.2f, 340, 52, rgba(225, 237, 252, 255));
        drawText(&itemOne, 42, 149, 0.48f, rgba(35, 65, 105, 255));
        drawText(&itemTwo, 42, 169, 0.42f, rgba(55, 75, 105, 255));
    } else {
        drawText(&itemOne, 38, 145, 0.52f, rgba(35, 65, 105, 255));
        drawText(&itemTwo, 38, 166, 0.45f, rgba(55, 75, 105, 255));
    }

    drawText(&statusText, 20, 218, 0.38f, rgba(180, 210, 245, 255));
}

static void drawBottomScreen(void)
{
    C2D_TargetClear(bottomTarget, rgba(232, 240, 250, 255));
    C2D_SceneBegin(bottomTarget);

    C2D_DrawRectSolid(0, 0, 0.1f, BOTTOM_W, 34, rgba(25, 74, 139, 255));
    /* Petit bandeau de navigation */
    C2D_DrawRectSolid(0, 34, 0.1f, BOTTOM_W, 2, rgba(87, 174, 245, 255));

    for (int i = 0; i < CATEGORY_COUNT; i++) {
        float y = 43.0f + (float)i * 26.0f;

        if (i == selectedCategory)
            C2D_DrawRectSolid(8, y - 3, 0.2f, 304, 23,
                              rgba(65, 145, 225, 255));
        else
            C2D_DrawRectSolid(8, y - 3, 0.2f, 304, 23,
                              rgba(250, 252, 255, 255));

        u32 textColor = (i == selectedCategory)
                      ? rgba(255, 255, 255, 255)
                      : rgba(35, 60, 90, 255);

        drawText(&categoryText[i], 18, y + 1, 0.43f, textColor);
    }

    C2D_DrawRectSolid(8, 229, 0.2f, 304, 1, rgba(170, 190, 215, 255));
    drawText(&touchHint, 10, 215, 0.31f, rgba(65, 85, 110, 255));
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    gfxInitDefault();

    if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)) {
        gfxExit();
        return 1;
    }

    if (!C2D_Init(C2D_DEFAULT_MAX_OBJECTS)) {
        C3D_Fini();
        gfxExit();
        return 1;
    }

    C2D_Prepare();
    topTarget = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    bottomTarget = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    initText();

    while (aptMainLoop()) {
        hidScanInput();
        u32 keysDown = hidKeysDown();

        if (keysDown & KEY_START)
            break;

        if (keysDown & KEY_UP) {
            selectedCategory--;
            if (selectedCategory < 0)
                selectedCategory = CATEGORY_COUNT - 1;
        }

        if (keysDown & KEY_DOWN) {
            selectedCategory++;
            if (selectedCategory >= CATEGORY_COUNT)
                selectedCategory = 0;
        }

        if (keysDown & KEY_A)
            showInfo = !showInfo;

        if (keysDown & KEY_B)
            showInfo = false;

        touchPosition touch;
        hidTouchRead(&touch);
        if (keysDown & KEY_TOUCH) {
            if (touch.py >= 40 && touch.py < 226) {
                int row = (touch.py - 40) / 26;
                if (row >= 0 && row < CATEGORY_COUNT) {
                    selectedCategory = row;
                    showInfo = true;
                }
            }
        }

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        drawTopScreen();
        drawBottomScreen();
        C3D_FrameEnd(0);
    }

    C2D_TextBufDelete(textBuf);
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    return 0;
}
