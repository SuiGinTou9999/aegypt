#include "viewport.h"
#include "screen_dimensions.h"

Viewport* VPInit(Viewport* v) {
	v->xu =  H/10;
	v->yu = -H/10;

	setXPan(0, v, ABS);
	setYPan(0, v, ABS);
	v->XPanStep = 1.0;
	v->YPanStep = 1.0;

	setXZoom(1, v, ABS);
	setYZoom(1, v, ABS);
	//v->XZoomFactor = 1.584893192; // 5rt(10)
	//v->YZoomFactor = 1.584893192;
	v->XZoomFactor = 1.528142136; // 5rt(25/3);
	v->YZoomFactor = 1.379729661; // 5rt(5)

	return v;
}

float Trans(float r, Viewport *v, Dimension d) {
	if (d == X) {
		return W/2 + v->xu * v->XZoom * (r - v->XPan);
	}
	if (d == Y) {
		return H/2 + v->yu * v->YZoom * (r - v->YPan);
	}
	else {
		return 0;
	}
}

bool DrawScale(Viewport *v, Dimension d) {
	u32 clrLine = C2D_Color32(0xCF, 0xCF, 0xCF, 0xFF);                           
	float thickness = 2;

	float logXZoom = logf(v->XZoom)/logf(v->XZoomFactor);
	float logYZoom = logf(v->YZoom)/logf(v->YZoomFactor);

	float XGap = powf(25.0f/3.0f, -floor(logXZoom / 5));
	float YGap = powf(5, -floor(logYZoom / 5));

	if (d == X) {
		for (float x = 0; x <= 9 / v->XZoom + v->XPan; x += XGap) {
			C2D_DrawLine(	Trans(x, v, X), 0, clrLine, \
										Trans(x, v, X), H, clrLine, thickness, 0);
		}
		for (float x = 0; x >= -9 / v->XZoom + v->XPan; x -= XGap) {
			C2D_DrawLine(	Trans(x, v, X), 0, clrLine, \
										Trans(x, v, X), H, clrLine, thickness, 0);
		}
		return true;
	} else if (d == Y) {
		for (float y = 0; y <= 5 / v->YZoom + v->YPan; y += YGap) {
			C2D_DrawLine(	0, Trans(y, v, Y), clrLine, \
										W, Trans(y, v, Y), clrLine, thickness, 0);
		}
		for (float y = 0; y >= -5 / v->YZoom + v->YPan; y -= YGap) {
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
		C2D_DrawLine(	0, Trans(0, v, Y), clrBlack, \
			 						W, Trans(0, v, Y), clrBlack, 2, 0);
	} else if (d == Y) {
		return \
		C2D_DrawLine(	Trans(0, v, X), 0, clrBlack, \
									Trans(0, v, X), H, clrBlack, 2, 0);
	}
	else {
		return false;
	}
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
		return v->XPan += x/v->XZoom;
	else
		return 0;
}

float setYPan(float y, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->YPan = y;
	else if (r == REL)
		return v->YPan += y/v->YZoom;
	else
		return 0;
}

float setXZoom(float x, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->XZoom = x;
	else if (r == REL)
		return v->XZoom *= x;
	else
		return 1;
}

float setYZoom(float y, Viewport* v, Relativity r) {
	if (r == ABS)
		return v->YZoom = y;
	else if (r == REL)
		return v->YZoom *= y;
	else
		return 1;
}

float getMinX(Viewport* v) {
	return -25.0f/3.0f / v->XZoom + v->XPan;
}

float getMaxX(Viewport* v) {
	return +25.0f/3.0f / v->XZoom + v->XPan;
}

float getMinY(Viewport* v) {
	return -5/v->YZoom + v->YPan;
}

float getMaxY(Viewport* v) {
	return +5/v->YZoom + v->YPan;
}
