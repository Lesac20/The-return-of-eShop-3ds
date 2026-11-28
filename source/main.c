
#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>

int main(int argc, char* argv[])
{
    gfxInitDefault();

    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    C3D_RenderTarget* top =
        C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    C3D_RenderTarget* bottom =
        C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    C2D_TextBuf staticBuf = C2D_TextBufNew(4096);
    C2D_Text text;

    C2D_TextParse(&text, staticBuf,
        "The Return of eShop\n\n"
        "Welcome to the Revival.\n"
        "Use D-Pad to navigate.\n"
        "Press START to exit.");

    C2D_TextOptimize(&text);

    while (aptMainLoop())
    {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START)
            break;

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

        C2D_TargetClear(top, C2D_Color32(0, 150, 255, 255));
        C2D_SceneBegin(top);

        C2D_DrawText(&text, C2D_AlignCenter,
            200.0f, 100.0f, 0.5f, 0.6f, 0.6f);

        C2D_TargetClear(bottom, C2D_Color32(240, 240, 240, 255));
        C2D_SceneBegin(bottom);

        C3D_FrameEnd(0);
    }

    C2D_TextBufDelete(staticBuf);
    C2D_Fini();
    C3D_Fini();
    gfxExit();

    return 0;
}
