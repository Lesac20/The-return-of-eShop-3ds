
#include <3ds.h>
#include <citro2d.h>
#include <citro3d.h>
#include <stdio.h>

#define COLOR_BG       C2D_Color32(12, 24, 55, 255)
#define COLOR_PANEL    C2D_Color32(24, 48, 91, 255)
#define COLOR_SELECTED C2D_Color32(35, 105, 190, 255)
#define COLOR_WHITE    C2D_Color32(255, 255, 255, 255)
#define COLOR_LIGHT    C2D_Color32(185, 210, 240, 255)
#define COLOR_BLUE     C2D_Color32(40, 130, 230, 255)

#define CATEGORY_COUNT 7

static const char *categories[CATEGORY_COUNT] = {
    "Nouveautes Revival",
    "Populaires",
    "Categories",
    "GameBrew / Homebrews",
    "Recherche",
    "Recommandations",
    "Favoris"
};

static int selectedCategory = 0;
static bool showInfo = false;

static C3D_RenderTarget *topScreen;
static C3D_RenderTarget *bottomScreen;

static void drawText(float x, float y, float scale,
                     u32 color, const char *text)
{
    C2D_TextBuf buffer = C2D_TextBufNew(256);
    C2D_Text parsedText;

    C2D_TextParse(&parsedText, buffer, text);
    C2D_TextOptimize(&parsedText);

    C2D_DrawText(&parsedText, 0, x, y, 0.5f,
                 scale, scale, color);

    C2D_TextBufDelete(buffer);
}

static void drawTopScreen(void)
{
    C2D_TargetClear(topScreen, COLOR_BG);
    C2D_SceneBegin(topScreen);

    C2D_DrawRectSolid(0, 0, 0, 400, 65, COLOR_BLUE);

    drawText(18, 12, 0.8f, COLOR_WHITE,
             "THE RETURN OF ESHOP");

    drawText(20, 42, 0.45f, COLOR_WHITE,
             "Le retour de la boutique Nintendo 3DS");

    C2D_DrawRectSolid(18, 85, 0, 364, 112, COLOR_PANEL);

    drawText(30, 98, 0.65f, COLOR_WHITE,
             categories[selectedCategory]);

    drawText(30, 135, 0.45f, COLOR_LIGHT,
             "Bienvenue dans votre nouvelle boutique !");

    drawText(30, 158, 0.4f, COLOR_LIGHT,
             "Prototype 0.2 - Demonstration");

    if (showInfo)
    {
        C2D_DrawRectSolid(18, 205, 0, 364, 25,
                          COLOR_SELECTED);

        drawText(25, 211, 0.35f, COLOR_WHITE,
                 "A : Fermer les informations");
    }
}

static void drawBottomScreen(void)
{
    C2D_TargetClear(bottomScreen, COLOR_BG);
    C2D_SceneBegin(bottomScreen);

    drawText(12, 10, 0.55f, COLOR_WHITE, "MENU");

    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        float y = 38.0f + (float)i * 27.0f;

        u32 color = (i == selectedCategory)
                    ? COLOR_SELECTED
                    : COLOR_PANEL;

        C2D_DrawRectSolid(8, y, 0, 304, 23, color);

        drawText(16, y + 5, 0.4f, COLOR_WHITE,
                 categories[i]);
    }

    drawText(10, 228, 0.3f, COLOR_LIGHT,
             "START : Quitter");
}

int main(void)
{
    gfxInitDefault();

    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    topScreen = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    bottomScreen = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    if (!topScreen || !bottomScreen)
    {
        C2D_Fini();
        C3D_Fini();
        gfxExit();
        return 1;
    }

    while (aptMainLoop())
    {
        hidScanInput();

        u32 pressedKeys = hidKeysDown();

        if (pressedKeys & KEY_START)
            break;

        if (pressedKeys & KEY_UP)
        {
            selectedCategory--;

            if (selectedCategory < 0)
                selectedCategory = CATEGORY_COUNT - 1;
        }

        if (pressedKeys & KEY_DOWN)
        {
            selectedCategory++;

            if (selectedCategory >= CATEGORY_COUNT)
                selectedCategory = 0;
        }

        if (pressedKeys & KEY_A)
            showInfo = !showInfo;

        if (pressedKeys & KEY_B)
            showInfo = false;

        if (pressedKeys & KEY_TOUCH)
        {
            touchPosition touch;
            hidTouchRead(&touch);

            if (touch.py >= 38 && touch.py < 227)
            {
                int index = (touch.py - 38) / 27;

                if (index >= 0 && index < CATEGORY_COUNT)
                {
                    selectedCategory = index;
                    showInfo = false;
                }
            }
        }

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

        drawTopScreen();
        drawBottomScreen();

        C3D_FrameEnd(0);
    }

    C2D_Fini();
    C3D_Fini();
    gfxExit();

    return 0;
}
