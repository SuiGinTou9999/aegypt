#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <3ds.h>
#include <citro2d.h>

#include "screen_dimensions.h"
#include "viewport.h"

bool ReadInput(Viewport*);
		
int main(int argc, char* argv[])
{
	gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
	PrintConsole* c = consoleInit(GFX_BOTTOM, NULL);
	c->fg = 2; // green for the hax0r aesthetic

	C3D_RenderTarget *top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

	// Create colors                                                              
	u32 clrBlack = C2D_Color32(0x00, 0x00, 0x00, 0xFF);                           
	u32 clrGray = C2D_Color32(0x7F, 0x7F, 0x7F, 0xFF);                           
	u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);                           
	u32 clrRed   = C2D_Color32(0xFF, 0x00, 0x00, 0xFF);                           
	u32 clrGreen = C2D_Color32(0x00, 0x7F, 0x00, 0xFF);                           
	u32 clrBlue  = C2D_Color32(0x00, 0x00, 0xFF, 0xFF);
	u32 clrCyan  = C2D_Color32(0x00, 0xCF, 0xAF, 0xFF);

	// Initialize viewport
	Viewport vp;
	Viewport *pvp = &vp;
	VPInit(pvp);

	// shameless self-attribution
	printf("AEgypt - von Dr. Soystein.\n");

	// Main loop
	while (aptMainLoop())
	{
		printf("\x1b[2;1HCPU:     %6.2f%%\x1b[K", C3D_GetProcessingTime()*6.0f);    
		printf("\x1b[3;1HGPU:     %6.2f%%\x1b[K", C3D_GetDrawingTime()*6.0f);       
		printf("\x1b[4;1HCmdBuf:  %6.2f%%\x1b[K", C3D_GetCmdBufUsage()*100.0f);
		printf("\x1b[5;1H\n\x1b[K");
		printf("\x1b[6;1H%12.4e < x < %12.4e\x1b[K", getMinX(pvp), getMaxX(pvp));
		printf("\x1b[7;1H%12.4e < y < %12.4e\x1b[K", getMinY(pvp), getMaxY(pvp));

		C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		C2D_TargetClear(top, clrWhite);                                             
    C2D_SceneBegin(top);
		
		if (ReadInput(pvp))
				break;

		// functions
		float f(float x) {
			return sin(x);
		}
		float g(float x) {
			return cos(x)/x;
		}

		C2D_DrawLine(	Trans(-5, pvp, X), Trans(-5, pvp, Y), clrRed, \
									Trans(10, pvp, X), Trans(10, pvp, Y), clrRed, 2, 0);
		C2D_DrawLine(	Trans(-5, pvp, X), Trans(5, pvp, Y), clrGreen, \
									Trans(-5, pvp, X), Trans(-7, pvp, Y), clrGreen, 2, 0);

		float dx = 2.0 * M_PI * (getMaxX(pvp) - getMinX(pvp))/1000.0f;
		for (float x = getMinX(pvp); x <= getMaxX(pvp); x += dx) {
			C2D_DrawLine(	Trans(x, pvp, X), Trans(f(x), pvp, Y), clrBlue, \
										Trans(x+dx, pvp, X), Trans(f(x+dx), pvp, Y), clrBlue, \
										2, 0);
		}

		for (float x = getMinX(pvp); x <= getMaxX(pvp); x += dx) {
			C2D_DrawLine(	Trans(x, pvp, X), Trans(g(x), pvp, Y), clrCyan, \
										Trans(x+dx, pvp, X), Trans(g(x+dx), pvp, Y), clrCyan, \
										2, 0);
		}

		// points
		C2D_DrawCircleSolid(Trans(-1, pvp, X), Trans(-3, pvp, Y), 0, 2, clrGreen);

		C3D_FrameEnd(0);
	}

	C2D_Fini();
	C3D_Fini();
	gfxExit();
	return 0;
}

bool ReadInput(Viewport* v) {
	hidScanInput();
	u32 kDown = hidKeysDown();

	if (kDown & KEY_START) {
		for (int i = 0; i < 20; ++i) {
			printf("I AM GOD HERE\n"); // creepypasta
			sleep(0.04);
		}
		return true;
	}

	if (kDown) {
		if (kDown & KEY_DRIGHT)
			setXPan(v->XPanStep, v, REL);
		if (kDown & KEY_DLEFT)
			setXPan(-v->XPanStep, v, REL);
		if (kDown & KEY_DUP)
			setYPan(v->YPanStep, v, REL);
		if (kDown & KEY_DDOWN)
			setYPan(-v->YPanStep, v, REL);

		if (kDown & KEY_X)
			setXZoom(v->XZoomFactor, v, REL);
		if (kDown & KEY_Y)
			setYZoom(v->YZoomFactor, v, REL);
		if (kDown & KEY_A)
			setXZoom(1.0f/v->XZoomFactor, v, REL);
		if (kDown & KEY_B)
			setYZoom(1.0f/v->YZoomFactor, v, REL);

		if (kDown & KEY_SELECT) 
			VPInit(v);
	}

	DrawScale(v, X);
	DrawScale(v, Y);

	DrawAxis(v, X);
	DrawAxis(v, Y);

	return false;
}
