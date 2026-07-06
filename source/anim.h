#pragma once

#include <math.h>

// Simple linear interpolation
static inline float lerpf(float a, float b, float t) {
	if (t <= 0.0f) return a;
	if (t >= 1.0f) return b;
	return a + (b - a) * t;
}

// Ease out quad (fast start, slow end)
static inline float easeOutQuad(float t) {
	if (t <= 0.0f) return 0.0f;
	if (t >= 1.0f) return 1.0f;
	return t * (2.0f - t);
}

// Ease out cubic
static inline float easeOutCubic(float t) {
	if (t <= 0.0f) return 0.0f;
	if (t >= 1.0f) return 1.0f;
	float f = t - 1.0f;
	return f * f * f + 1.0f;
}

// Spring-like damping state
typedef struct {
	float val;
	float target;
	float vel;
} AnimFloat;

static inline void animUpdate(AnimFloat* a, float stiffness, float damping) {
	float force = (a->target - a->val) * stiffness;
	a->vel = (a->vel + force) * damping;
	a->val += a->vel;
}
