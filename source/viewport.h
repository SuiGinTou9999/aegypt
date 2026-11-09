#ifndef VIEWPORT_H
#define VIEWPORT_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <3ds.h>
#include <citro2d.h>

enum class Dimension {
	X,
	Y,
	Z
};

enum class Relativity {
	absolute,
	relative
};

typedef struct {
	float xPan; // viewport x-pan, in units
	float yPan;

	float xPanStep; // default panning step, in units
	float yPanStep;
	
	float xZoom; // viewport x-zoom
	float yZoom;

	float xZoomFactor; // typical zooming factor
	float yZoomFactor;

	float xu; // unit vector for x-axis in px/u
	float yu; // similar, but must be negated*

	/* 	customarily (cartesianally), 'up' is positive. but on monitors, the
	 		reverse is true. so we must negate pixel displacements in order to
	 		direct them like cartesian displacements, and vice versa */
} Viewport;

Viewport* viewportInit(Viewport*);

float getXPan(Viewport*);
float getYPan(Viewport*);
float getXZoom(Viewport*);
float getYZoom(Viewport*);

float setXPan(float, Viewport*, Relativity);
float setYPan(float, Viewport*, Relativity);
float setXZoom(float, Viewport*, Relativity);
float setYZoom(float, Viewport*, Relativity);

float T(float, Viewport*, Dimension);
bool drawScale(Viewport*, Dimension);
bool drawAxis(Viewport*, Dimension);

float getMinX(Viewport*);
float getMaxX(Viewport*);
float getMinY(Viewport*);
float getMaxY(Viewport*);

#endif
