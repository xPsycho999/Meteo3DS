#pragma once

#include <citro2d.h>
#include "weather.h"
#include "geocode.h"

#define SCREEN_TOP_W   400.0f
#define SCREEN_BOT_W   320.0f
#define SCREEN_H       240.0f

#define MAX_CITIES     6
#define CITY_Y0        36
#define CITY_ROWH      24

#define APP_VERSION    "1.1.1"

typedef enum { TAB_TODAY, TAB_HOURLY, TAB_DAILY, TAB_AIR, TAB_CITIES, TAB_COUNT } Tab;

extern City        g_cities[MAX_CITIES];
extern int         g_nCities;
extern int         g_active;
extern char        g_status[64];
extern C2D_TextBuf g_textBuf;
extern Tab         g_tab;
extern bool        g_unitF;
extern bool        g_windMs;
extern bool        g_stale;
extern bool        g_settingsOpen;
extern bool        g_creditsOpen;

// Shared drawing helpers
void drawText(float x, float y, float scale, u32 color, const char *fmt, ...);
void drawTextAlpha(float x, float y, float scale, u32 color, float alpha, const char *fmt, ...);
void drawGradient(float w, float h, u32 top, u32 bottom);
u32 lerpColor(u32 a, u32 b, float t);
void drawSpinner(float cx, float cy, float r, float anim, u32 color);
void drawWifi(float x, float y, int strength, u32 on, u32 off);

int tDisp(double c);
const char *tU(void);
int wDisp(double kmh);
const char *wU(void);

void fmtHM(long utc, long offset, char *out, size_t cap);
const char *weekday(long utc, long offset);

// Main rendering functions
void renderTop(const Forecast *fc, float anim);
void renderBottom(const Forecast *fc, bool loading, float anim);
