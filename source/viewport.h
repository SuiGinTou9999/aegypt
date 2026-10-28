#ifndef VIEWPORT
#define VIEWPORT

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include <3ds.h>
#include <citro2d.h>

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

	float XPanStep; // typical panning step, in units
	float YPanStep;
	
	float XZoom; // viewport x-zoom
	float YZoom;

	float XZoomFactor; // typical zooming factor
	float YZoomFactor;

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

float Trans(float, Viewport*, Dimension);
bool DrawScale(Viewport*, Dimension);
bool DrawAxis(Viewport*, Dimension);

float getMinX(Viewport*);
float getMaxX(Viewport*);
float getMinY(Viewport*);
float getMaxY(Viewport*);

#endif
