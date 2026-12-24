#include <3ds.h>
#include <citro2d.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "weather.h"
#include "geocode.h"
#include "config.h"
#include "theme.h"
#include "icons.h"
#include "bignum.h"
#include "http.h"
#include "i18n.h"

#include "ui.h"
#include "anim.h"

City        g_cities[MAX_CITIES];
int         g_nCities = 0;
int         g_active = 0;
char        g_status[64] = "";
C2D_TextBuf g_textBuf;
Tab         g_tab = TAB_TODAY;
bool        g_unitF = false;        // false = °C, true = °F
bool        g_windMs = false;       // false = km/h, true = m/s
bool        g_stale = false;        // shown forecast is old: the last fetch failed
bool        g_settingsOpen = false;
bool        g_creditsOpen  = false;   // Credits sub-screen (within settings)

// --- Background network worker -------------------------------------------------
typedef enum { JOB_NONE, JOB_FETCH, JOB_SEARCH, JOB_IPADD } JobType;

static volatile bool    g_running      = true;
static volatile JobType g_job          = JOB_NONE;
static volatile bool    g_resultReady  = false;
static volatile bool    g_searchOk     = false;
static volatile bool    g_searchFailed = false;
static volatile bool    g_inflight     = false;
static char             g_reqQuery[64];
static City             g_workCity;
static Forecast         g_workFc;

static void workerMain(void *arg) {
	(void)arg;
	while (g_running) {
		JobType job = g_job;
		if (job != JOB_NONE) {
			g_job = JOB_NONE;
			if (job == JOB_SEARCH) {
				City found;
				if (geoSearchCity(g_reqQuery, &found)) {
					g_workCity = found;
					g_searchOk = true;
				} else {
					g_searchFailed = true;
					continue;
				}
			} else if (job == JOB_IPADD) {
				City found;
				if (geoLocateByIP(&found)) {
					g_workCity = found;
					g_searchOk = true;
				} else {
					g_searchFailed = true;
					continue;
				}
			}
			Forecast fc;
			weatherFetch((City *)&g_workCity, &fc);
			if (fc.now.ok) airFetch((City *)&g_workCity, &fc.air);
			g_workFc = fc;
			g_resultReady = true;
		}
		svcSleepThread(15ULL * 1000 * 1000);
	}
}

// --- City store actions --------------------------------------------------------
static void fetchActive(void) {
	g_status[0] = '\0';
	g_workCity = g_cities[g_active];
	g_job = JOB_FETCH;
	g_inflight = true;
}

static void cityAdd(const City *c) {
	if (g_nCities >= MAX_CITIES) { snprintf(g_status, sizeof(g_status), "%s", tr("Liste voll", "List full")); return; }
	g_cities[g_nCities] = *c;
	g_active = g_nCities;
	g_nCities++;
	configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
	snprintf(g_status, sizeof(g_status), "%s", tr("Stadt gespeichert", "City saved"));
}

static void citySwitch(int idx) {
	if (idx < 0 || idx >= g_nCities || idx == g_active) return;
	g_active = idx;
	configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
	fetchActive();
}

static void cityDelete(int idx) {
	if (idx < 0 || idx >= g_nCities || g_nCities <= 1) return;
	for (int i = idx; i < g_nCities - 1; i++) g_cities[i] = g_cities[i + 1];
	g_nCities--;
	if (g_active >= g_nCities) g_active = g_nCities - 1;
	else if (g_active > idx)   g_active--;
	configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
	fetchActive();
}

// Drawing logic is handled by ui.c

static void drawSplash(C3D_RenderTarget *top, C3D_RenderTarget *bot, const char *msg) {
	C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
	C2D_TextBufClear(g_textBuf);
	C2D_TargetClear(top, C2D_Color32(0x14, 0x1e, 0x3c, 0xFF));
	C2D_SceneBegin(top);
	drawText(16, 100, 0.7f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), "%s", msg);
	C2D_TargetClear(bot, C2D_Color32(0x1c, 0x24, 0x33, 0xFF));
	C2D_SceneBegin(bot);
	C3D_FrameEnd(0);
}

static void resolveStartupCities(void) {
	if (configLoad(g_cities, MAX_CITIES, &g_nCities, &g_active, &g_unitF, &g_windMs, &g_lang) && g_nCities > 0) {
		snprintf(g_status, sizeof(g_status), "%s", tr("Gespeichert", "Loaded"));
		return;
	}
	if (geoLocateByIP(&g_cities[0])) {
		g_nCities = 1; g_active = 0;
		configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
		snprintf(g_status, sizeof(g_status), "%s", tr("Standort per IP", "Location via IP"));
		return;
	}
	snprintf(g_cities[0].name, sizeof(g_cities[0].name), "Berlin");
	g_cities[0].lat = 52.5200; g_cities[0].lon = 13.4050;
	g_nCities = 1; g_active = 0;
	snprintf(g_status, sizeof(g_status), "%s", tr("Standardstadt", "Default city"));
}

static bool askCity(char *out, size_t cap) {
	SwkbdState swkbd;
	out[0] = '\0';
	swkbdInit(&swkbd, SWKBD_TYPE_NORMAL, 2, cap - 1);
	swkbdSetHintText(&swkbd, tr("Stadt eingeben", "Enter city"));
	SwkbdButton btn = swkbdInputText(&swkbd, out, cap);
	return btn == SWKBD_BUTTON_RIGHT && out[0] != '\0';
}

static void dispatchSearch(const char *q) {
	strncpy(g_reqQuery, q, sizeof(g_reqQuery) - 1);
	g_reqQuery[sizeof(g_reqQuery) - 1] = '\0';
	g_searchOk = false;
	g_job = JOB_SEARCH;
	g_inflight = true;
	snprintf(g_status, sizeof(g_status), tr("Suche \"%.40s\"...", "Searching \"%.40s\"..."), q);
}

int main(int argc, char **argv) {
	gfxInitDefault();
	httpcInit(0);
	C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
	C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
	C2D_Prepare();

	C3D_RenderTarget *top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
	C3D_RenderTarget *bot = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
	g_textBuf = C2D_TextBufNew(8192);

	i18nInit();   // pick DE/EN from the console language (config may override below)
	drawSplash(top, bot, tr("Standort wird ermittelt...", "Detecting location..."));
	resolveStartupCities();

	s32 prio = 0x30;
	svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
	Thread worker = threadCreate(workerMain, NULL, 32 * 1024, prio - 1, -1, false);

	Forecast fc;
	memset(&fc, 0, sizeof(fc));
	City fcCity = g_cities[g_active];   // the city fc belongs to
	cacheLoad(&fcCity, &fc);

	g_workCity = g_cities[g_active];
	g_job = JOB_FETCH;
	g_inflight = true;
	float anim = 0.0f;

	while (aptMainLoop()) {
		anim += 1.0f;
		hidScanInput();
		u32 kDown = hidKeysDown();

		if (kDown & KEY_START) break;
		if (kDown & KEY_SELECT) { 
			g_settingsOpen = !g_settingsOpen; 
			g_creditsOpen = false; 
		}
		if ((kDown & KEY_B) && g_settingsOpen && g_creditsOpen) g_creditsOpen = false;

		// Tab + city navigation (disabled while the settings overlay is open).
		if (!g_settingsOpen) {
			if (kDown & KEY_R) { g_tab = (Tab)((g_tab + 1) % TAB_COUNT); }
			if (kDown & KEY_L) { g_tab = (Tab)((g_tab + TAB_COUNT - 1) % TAB_COUNT); }
			if (!g_inflight && g_nCities > 1) {
				if (kDown & KEY_DRIGHT) citySwitch((g_active + 1) % g_nCities);
				if (kDown & KEY_DLEFT)  citySwitch((g_active + g_nCities - 1) % g_nCities);
			}
		}

		// Touch handling.
		if (kDown & KEY_TOUCH) {
			touchPosition tp;
			hidTouchRead(&tp);
			if (tp.py >= 206) {                       // tab bar
				Tab newTab = (Tab)(tp.px / (320 / TAB_COUNT));
				if (g_tab != newTab) {
					g_tab = newTab;
				}
				g_settingsOpen = false;
				g_creditsOpen = false;
			} else if (g_creditsOpen) {               // credits: tap anywhere returns
				g_creditsOpen = false;
			} else if (g_settingsOpen) {              // settings rows
				if (tp.py >= 40 && tp.py < 70) {
					g_unitF = !g_unitF;
					configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
				} else if (tp.py >= 70 && tp.py < 100) {
					g_windMs = !g_windMs;
					configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
				} else if (tp.py >= 100 && tp.py < 130) {
					g_lang = (g_lang == LANG_DE) ? LANG_EN : LANG_DE;
					configSave(g_cities, g_nCities, g_active, g_unitF, g_windMs, g_lang);
				} else if (tp.py >= 130 && tp.py < 160 && !g_inflight && g_nCities < MAX_CITIES) {
					g_job = JOB_IPADD;
					g_inflight = true;
					snprintf(g_status, sizeof(g_status), "%s", tr("Standort wird ermittelt...", "Detecting location..."));
				} else if (tp.py >= 160 && tp.py < 190) {
					g_creditsOpen = true;
				}
			} else if (g_tab == TAB_CITIES && !g_inflight) {
				int rel = (int)tp.py - CITY_Y0;
				int idx = (rel >= 0) ? rel / CITY_ROWH : -1;
				if (idx >= 0 && idx < g_nCities) {
					if (tp.px >= 284 && g_nCities > 1) cityDelete(idx);
					else                                citySwitch(idx);
				} else if (idx == g_nCities && g_nCities < MAX_CITIES) {
					char q[64];
					if (askCity(q, sizeof(q))) dispatchSearch(q);
				}
			}
		}

		if (!g_inflight && !g_settingsOpen) {
			if (kDown & KEY_X) fetchActive();
			else if (kDown & KEY_Y) {
				char q[64];
				if (askCity(q, sizeof(q))) dispatchSearch(q);
			}
		}

		// Consume worker results.
		if (g_resultReady) {
			g_resultReady = false;
			g_inflight = false;
			g_status[0] = '\0';
			if (g_searchOk) {
				g_searchOk = false;
				cityAdd(&g_workCity);    // append + activate + persist
			}
			// A full list rejects the found city; its forecast must not replace
			// the one of the active city then.
			if (citySame(&g_workCity, &g_cities[g_active])) {
				if (g_workFc.now.ok) {
					fc = g_workFc;
					g_stale = false;
					cacheSave(&g_workCity, &fc);
				} else if (fc.now.ok && citySame(&fcCity, &g_workCity)) {
					g_stale = true;      // keep showing the last good forecast
				} else {
					fc = g_workFc;       // nothing to fall back on: show the error
				}
				fcCity = g_workCity;
			}
		}
		if (g_searchFailed) {
			g_searchFailed = false;
			g_inflight = false;
			snprintf(g_status, sizeof(g_status), tr("\"%.40s\" nicht gefunden", "\"%.40s\" not found"), g_reqQuery);
		}

		// After a switch, never show the previous city's forecast under the new name.
		if (!citySame(&fcCity, &g_cities[g_active])) {
			memset(&fc, 0, sizeof(fc));
			fcCity = g_cities[g_active];
			g_stale = false;
			cacheLoad(&fcCity, &fc);
		}

		C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		C2D_TextBufClear(g_textBuf);

		C2D_TargetClear(top, C2D_Color32(0x00, 0x00, 0x00, 0xFF));
		C2D_SceneBegin(top);
		renderTop(&fc, anim);

		C2D_TargetClear(bot, C2D_Color32(0x1c, 0x24, 0x33, 0xFF));
		C2D_SceneBegin(bot);
		renderBottom(&fc, g_inflight, anim);

		C3D_FrameEnd(0);
	}

	g_running = false;
	httpSetCancel(true);
	threadJoin(worker, U64_MAX);
	threadFree(worker);

	C2D_TextBufDelete(g_textBuf);
	C2D_Fini();
	C3D_Fini();
	httpcExit();
	gfxExit();
	return 0;
}
