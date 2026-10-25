#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <3ds.h>
#include <citro2d.h>

#define W 400	
#define H 240

typedef enum {
	X,
	Y,
	Z
} Dimension;

typedef enum {
	ABS,
	REL
} Relativity;

typedef struct {
	float XPan; // viewport x-pan, in units
	float YPan;
	
	float XZoom; // viewport x-zoom
	float YZoom;

	float xu; // unit vector for x-axis in px/u
	float yu; // similar, but must be negated*

	/* 	customarily (cartesianally), 'up' is positive. but on monitors, the
	 		reverse is true. so we must negate pixel displacements in order to
	 		direct them like cartesian displacements, and vice versa */
} Viewport;

Viewport* VPInit(Viewport*);

float getXPan(Viewport*);
float getYPan(Viewport*);
float getXZoom(Viewport*);
float getYZoom(Viewport*);

float setXPan(float, Viewport*, Relativity);
float setYPan(float, Viewport*, Relativity);
float setXZoom(float, Viewport*, Relativity);
float setYZoom(float, Viewport*, Relativity);

bool ReadInput(Viewport*);
float Trans(float, Viewport*, Dimension);
bool DrawScale(Viewport*, Dimension);
bool DrawAxis(Viewport*, Dimension);

		
int main(int argc, char* argv[])
{
	gfxInitDefault();
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();
	consoleInit(GFX_BOTTOM, NULL);

	C3D_RenderTarget *top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

	// Create colors                                                              
	u32 clrBlack = C2D_Color32(0x00, 0x00, 0x00, 0xFF);                           
	u32 clrGray = C2D_Color32(0x7F, 0x7F, 0x7F, 0xFF);                           
	u32 clrWhite = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);                           
	u32 clrRed   = C2D_Color32(0xFF, 0x00, 0x00, 0xFF);                           
	u32 clrGreen = C2D_Color32(0x00, 0x7F, 0x00, 0xFF);                           
	u32 clrBlue  = C2D_Color32(0x00, 0x00, 0xFF, 0xFF);

	// Initialize viewport
	Viewport vp;
	vp.XPan = 	0;
	vp.YPan = 	0;

	vp.XZoom = 1.2;
	vp.YZoom = 1.2;

	vp.xu =		H / 10 * vp.XZoom;
	vp.yu = -	(H / 10) * vp.YZoom;

	Viewport *pvp = &vp;

	// shameless plug
	printf("AEgypt - von Dr. Soystein.\n");

	// Main loop
	while (aptMainLoop())
	{
		printf("\x1b[2;1HCPU:     %6.2f%%\x1b[K", C3D_GetProcessingTime()*6.0f);    
		printf("\x1b[3;1HGPU:     %6.2f%%\x1b[K", C3D_GetDrawingTime()*6.0f);       
		printf("\x1b[4;1HCmdBuf:  %6.2f%%\x1b[K", C3D_GetCmdBufUsage()*100.0f);

		C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		C2D_TargetClear(top, clrWhite);                                             
    C2D_SceneBegin(top);
		
		if (ReadInput(pvp))
				break;

		// functions
		C2D_DrawLine(	Trans(-5, pvp, X), Trans(-5, pvp, Y), clrRed, \
									Trans(10, pvp, X), Trans(10, pvp, Y), clrRed, 2, 0);
		C2D_DrawLine(	Trans(-5, pvp, X), Trans(5, pvp, Y), clrGreen, \
									Trans(-5, pvp, X), Trans(-7, pvp, Y), clrGreen, 2, 0);

		// points
		C2D_DrawCircleSolid(Trans(-1, pvp, X), Trans(-3, pvp, Y), 0, 3, clrGreen);

		C3D_FrameEnd(0);
	}

	C2D_Fini();
	C3D_Fini();
	gfxExit();
	return 0;
}

bool DrawScale(Viewport *v, Dimension d) {
	u32 clrLine = C2D_Color32(0xCF, 0xCF, 0xCF, 0xFF);                           
	float thickness = 2;

	if (d == X) {
		for (float x = 0; x <= 8 / v->XZoom + v->XPan; ++x) {
			C2D_DrawLine(	Trans(x, v, X), 0, clrLine, \
										Trans(x, v, X), H, clrLine, thickness, 0);
		}
		for (float x = 0; x >= -8 / v->XZoom + v->XPan; --x) {
			C2D_DrawLine(	Trans(x, v, X), 0, clrLine, \
										Trans(x, v, X), H, clrLine, thickness, 0);
		}
		return true;
	} else if (d == Y) {
		for (float y = 0; y <= 5 / v->YZoom + v->YPan; ++y) {
			C2D_DrawLine(	0, Trans(y, v, Y), clrLine, \
										W, Trans(y, v, Y), clrLine, thickness, 0);
		}
		for (float y = 0; y >= -5 / v->YZoom + v->YPan; --y) {
			C2D_DrawLine(	0, Trans(y, v, Y), clrLine, \
										W, Trans(y, v, Y), clrLine, thickness, 0);
		}
		return true;
	} else {
		return false;
	}
}

bool DrawAxis(Viewport* v, Dimension d) {
	u32 clrBlack = C2D_Color32(0x00, 0x00, 0x00, 0xFF);                           
	if (d == X) {
		return \
		C2D_DrawLine(	0, Trans(-v->YPan, v, Y) + v->YPan*v->yu, clrBlack, \
			 						W, Trans(-v->YPan, v, Y) + v->YPan*v->yu, clrBlack, 2, 0);
	} else if (d == Y) {
		return \
		C2D_DrawLine(	Trans(-v->XPan, v, X) + v->XPan*v->xu, 0, clrBlack, \
									Trans(-v->XPan, v, X) + v->XPan*v->xu, H, clrBlack, 2, 0);
	}
	else {
		return false;
	}
}

float Trans(float r, Viewport *v, Dimension d) {
	if (d == X) {
		return (r - v->XPan) * v->xu + W/2;
	}
	if (d == Y) {
		return (r - v->YPan) * v->yu + H/2;
	}
	else {
		return 0;
	}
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

	if (kDown & KEY_DRIGHT)
		++v->XPan;
	if (kDown & KEY_DLEFT)
		--v->XPan;
	if (kDown & KEY_DUP)
		++v->YPan;
	if (kDown & KEY_DDOWN)
		--v->YPan;

	if (kDown & KEY_X)
		setXZoom(1.2, v, REL);
	if (kDown & KEY_Y)
		setYZoom(1.2, v, REL);
	if (kDown & KEY_A)
		setXZoom(1/1.2, v, REL);
	if (kDown & KEY_B)
		setYZoom(1/1.2, v, REL);

	if (kDown & KEY_SELECT) 
		VPInit(v);

	DrawScale(v, X);
	DrawScale(v, Y);

	DrawAxis(v, X);
	DrawAxis(v, Y);

	return false;
}

float getXPan(Viewport* v) {
	return v->XPan;
}

float getYPan(Viewport* v) {
	return v->YPan;
}

float getXZoom(Viewport* v) {
	return v->XZoom;
}

float getYZoom(Viewport* v) {
	return v->YZoom;
}

float setXPan(float x, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->XPan = x;
	else if (r == REL)
		return v->XPan += x;
	else
		return 0;
}

float setYPan(float y, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->YPan = y;
	else if (r == REL)
		return v->YPan += y;
	else
		return 0;
}

float setXZoom(float x, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->xu = H/10 * x, v->XZoom = x;
	else if (r == REL)
		return v->xu *= x, v->XZoom *= x;
	else
		return 1;
}

float setYZoom(float y, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->yu = -H/10 * y, v->YZoom = y;
	else if (r == REL)
		return v->yu *= y, v->YZoom *= y;
	else
		return 1;
}

Viewport* VPInit(Viewport* v) {
	setXPan(0, v, ABS);
	setYPan(0, v, ABS);
	setXZoom(1.2, v, ABS);
	setYZoom(1.2, v, ABS);

	return v;
}
