#include "viewport.h"
#include "screen_dimensions.h"

Viewport* viewportInit(Viewport* v) {
	v->xu =  H/10;
	v->yu = -H/10;

	setXPan(0, v, Relativity::absolute);
	setYPan(0, v, Relativity::absolute);
	v->xPanStep = 1.0;
	v->yPanStep = 1.0;

	setXZoom(1, v, Relativity::absolute);
	setYZoom(1, v, Relativity::absolute);
	v->xZoomFactor = 1.528142136; // 5rt(25/3);
	v->yZoomFactor = 1.379729661; // 5rt(5)

	return v;
}

/* The T function takes a Cartesian coordinate pair and returns the
 * correspondingscreen position given the state of the viewport. */
float T(float r, Viewport *v, Dimension d) {
	if (d == Dimension::X) {
		return W/2 + v->xu * v->xZoom * (r - v->xPan);
	}
	if (d == Dimension::Y) {
		return H/2 + v->yu * v->yZoom * (r - v->yPan);
	}
	else {
		return 0;
	}
}

bool drawScale(Viewport *v, Dimension d) {
	u32 clrLine = C2D_Color32(0xCF, 0xCF, 0xCF, 0xFF);                           
	float thickness = 2;

	float logXZoom = logf(v->xZoom)/logf(v->xZoomFactor);
	float logYZoom = logf(v->yZoom)/logf(v->yZoomFactor);

	float xGap = powf(25.0f/3.0f, -floor(logXZoom / 5));
	float yGap = powf(5, -floor(logYZoom / 5));

	if (d == Dimension::X) {
		for (float x = 0; x <= 9 / v->xZoom + v->xPan; x += xGap) {
			C2D_DrawLine(	T(x, v, Dimension::X), 0, clrLine, \
										T(x, v, Dimension::X), H, clrLine, thickness, 0);
		}
		for (float x = 0; x >= -9 / v->xZoom + v->xPan; x -= xGap) {
			C2D_DrawLine(	T(x, v, Dimension::X), 0, clrLine, \
										T(x, v, Dimension::X), H, clrLine, thickness, 0);
		}
		return true;
	} else if (d == Dimension::Y) {
		for (float y = 0; y <= 5 / v->yZoom + v->yPan; y += yGap) {
			C2D_DrawLine(	0, T(y, v, Dimension::Y), clrLine, \
										W, T(y, v, Dimension::Y), clrLine, thickness, 0);
		}
		for (float y = 0; y >= -5 / v->yZoom + v->yPan; y -= yGap) {
			C2D_DrawLine(	0, T(y, v, Dimension::Y), clrLine, \
										W, T(y, v, Dimension::Y), clrLine, thickness, 0);
		}
		return true;
	} else {
		return false;
	}
}

bool drawAxis(Viewport* v, Dimension d) {
	u32 clrBlack = C2D_Color32(0x00, 0x00, 0x00, 0xFF);                           
	if (d == Dimension::X) {
		return \
		C2D_DrawLine(	0, T(0, v, Dimension::Y), clrBlack, \
			 						W, T(0, v, Dimension::Y), clrBlack, 2, 0);
	} else if (d == Dimension::Y) {
		return \
		C2D_DrawLine(	T(0, v, Dimension::X), 0, clrBlack, \
									T(0, v, Dimension::X), H, clrBlack, 2, 0);
	}
	else {
		return false;
	}
}

float getXPan(Viewport* v) {
	return v->xPan;
}

float getYPan(Viewport* v) {
	return v->yPan;
}

float getXZoom(Viewport* v) {
	return v->xZoom;
}

float getYZoom(Viewport* v) {
	return v->yZoom;
}

float setXPan(float x, Viewport* v, Relativity r) {
	if (r == Relativity::absolute)
		return v->xPan = x;
	else if (r == Relativity::relative)
		return v->xPan += x/v->xZoom;
	else
		return 0;
}

float setYPan(float y, Viewport* v, Relativity r) {
	if (r == Relativity::absolute)
		return v->yPan = y;
	else if (r == Relativity::relative)
		return v->yPan += y/v->yZoom;
	else
		return 0;
}

float setXZoom(float x, Viewport* v, Relativity r) {
	if (r == Relativity::absolute)
		return v->xZoom = x;
	else if (r == Relativity::relative)
		return v->xZoom *= x;
	else
		return 1;
}

float setYZoom(float y, Viewport* v, Relativity r) {
	if (r == Relativity::absolute)
		return v->yZoom = y;
	else if (r == Relativity::relative)
		return v->yZoom *= y;
	else
		return 1;
}

float getMinX(Viewport* v) {
	return -25.0f/3.0f / v->xZoom + v->xPan;
}

float getMaxX(Viewport* v) {
	return +25.0f/3.0f / v->xZoom + v->xPan;
}

float getMinY(Viewport* v) {
	return -5/v->yZoom + v->yPan;
}

float getMaxY(Viewport* v) {
	return +5/v->yZoom + v->yPan;
}
