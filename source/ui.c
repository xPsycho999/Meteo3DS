#include <3ds.h>
#include <citro2d.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include "ui.h"
#include "theme.h"
#include "icons.h"
#include "bignum.h"
#include "i18n.h"
#include "anim.h"

static u32 applyAlpha(u32 color, float alpha) {
	int r = color & 0xFF;
	int g = (color >> 8) & 0xFF;
	int b = (color >> 16) & 0xFF;
	int a = (color >> 24) & 0xFF;
	a = (int)(a * alpha);
	if (a > 255) a = 255;
	if (a < 0) a = 0;
	return C2D_Color32(r, g, b, a);
}

void drawText(float x, float y, float scale, u32 color, const char *fmt, ...) {
	char tmp[256];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(tmp, sizeof(tmp), fmt, ap);
	va_end(ap);
	C2D_Text text;
	C2D_TextParse(&text, g_textBuf, tmp);
	C2D_TextOptimize(&text);
	C2D_DrawText(&text, C2D_WithColor, x, y, 0.0f, scale, scale, color);
}

void drawTextAlpha(float x, float y, float scale, u32 color, float alpha, const char *fmt, ...) {
	char tmp[256];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(tmp, sizeof(tmp), fmt, ap);
	va_end(ap);
	C2D_Text text;
	C2D_TextParse(&text, g_textBuf, tmp);
	C2D_TextOptimize(&text);
	C2D_DrawText(&text, C2D_WithColor, x, y, 0.0f, scale, scale, applyAlpha(color, alpha));
}

void drawGradient(float w, float h, u32 top, u32 bottom) {
	C2D_DrawRectangle(0, 0, 0.0f, w, h, top, top, bottom, bottom);
}

int tDisp(double c)        { return (int)lround(g_unitF ? c * 9.0 / 5.0 + 32.0 : c); }
const char *tU(void)       { return g_unitF ? "\xC2\xB0""F" : "\xC2\xB0""C"; }
int wDisp(double kmh)      { return (int)lround(g_windMs ? kmh / 3.6 : kmh); }
const char *wU(void)       { return g_windMs ? "m/s" : "km/h"; }

u32 lerpColor(u32 a, u32 b, float t) {
	int ar = a & 0xFF, ag = (a >> 8) & 0xFF, ab = (a >> 16) & 0xFF;
	int br = b & 0xFF, bg = (b >> 8) & 0xFF, bb = (b >> 16) & 0xFF;
	return C2D_Color32(ar + (int)((br - ar) * t), ag + (int)((bg - ag) * t),
	                   ab + (int)((bb - ab) * t), 0xFF);
}

void drawSpinner(float cx, float cy, float r, float anim, u32 color) {
	float bw = r * 0.55f;
	float step = r * 0.75f;
	int px[8] = {-1,  0,  1,  1,  1,  0, -1, -1};
	int py[8] = {-1, -1, -1,  0,  1,  1,  1,  0};
	float speed = anim * 0.15f;
	
	for (int i = 0; i < 8; i++) {
		float dist = fmodf(speed - i, 8.0f);
		if (dist < 0.0f) dist += 8.0f;
		float fade = 1.0f - (dist / 4.0f);
		if (fade < 0.20f) fade = 0.20f;
		u32 c = applyAlpha(color, fade);
		C2D_DrawRectSolid(cx + px[i] * step - bw * 0.5f, cy + py[i] * step - bw * 0.5f, 0.0f, bw, bw, c);
	}
	float center_fade = 0.5f + 0.5f * sinf(anim * 0.1f);
	if (center_fade < 0.20f) center_fade = 0.20f;
	u32 cc = applyAlpha(color, center_fade);
	C2D_DrawRectSolid(cx - bw * 0.5f, cy - bw * 0.5f, 0.0f, bw, bw, cc);
}

void fmtHM(long utc, long offset, char *out, size_t cap) {
	long l = utc + offset;
	long h = (l / 3600) % 24, m = (l / 60) % 60;
	if (h < 0) h += 24;
	if (m < 0) m += 60;
	snprintf(out, cap, "%02ld:%02ld", h, m);
}

// Local date and time of a forecast, e.g. "24.12. 14:30" / "24 Dec 14:30".
static void fmtStamp(long utc, long offset, char *out, size_t cap) {
	time_t local = (time_t)(utc + offset);
	struct tm tm;
	gmtime_r(&local, &tm);
	strftime(out, cap, tr("%d.%m. %H:%M", "%d %b %H:%M"), &tm);
}

const char *weekday(long utc, long offset) {
	static const char *de[7] = { "So", "Mo", "Di", "Mi", "Do", "Fr", "Sa" };
	static const char *en[7] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
	long days = (utc + offset) / 86400;
	int idx = (int)(((days + 4) % 7 + 7) % 7);
	return (g_lang == LANG_DE ? de : en)[idx];
}

void drawWifi(float x, float y, int strength, u32 on, u32 off) {
	for (int i = 0; i < 3; i++) {
		float bw = 4.0f, gap = 2.0f, h = 5.0f + i * 5.0f;
		C2D_DrawRectSolid(x + i * (bw + gap), y - h, 0.0f, bw, h, (i < strength) ? on : off);
	}
}

// Draw environmental effects on the top screen
static void drawBackgroundEffects(float anim, int is_day) {
	if (!is_day) {
		// Draw twinkling stars
		u32 starCol = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
		for(int i=0; i<30; i++) {
			float sx = (float)((i * 137) % (int)SCREEN_TOP_W);
			float sy = (float)((i * 93) % 180);
			float s_anim = anim * 0.02f + i;
			float alpha = 0.3f + 0.5f * sinf(s_anim);
			if(alpha > 0.0f) {
				C2D_DrawRectSolid(sx, sy, 0.0f, 2.0f, 2.0f, applyAlpha(starCol, alpha));
			}
		}
	} else {
		// Draw subtle moving clouds
		u32 cloudCol = C2D_Color32(0xFF, 0xFF, 0xFF, 0x15);
		float speed = 0.1f;
		for(int i=0; i<3; i++) {
			float cx = fmodf((i * 150) + anim * speed, SCREEN_TOP_W + 100) - 50;
			float cy = 40.0f + i * 30.0f;
			C2D_DrawCircleSolid(cx, cy, 0.0f, 30.0f + i*10.0f, cloudCol);
			C2D_DrawCircleSolid(cx + 40.0f, cy + 10.0f, 0.0f, 20.0f + i*5.0f, cloudCol);
			C2D_DrawCircleSolid(cx - 30.0f, cy + 5.0f, 0.0f, 25.0f + i*5.0f, cloudCol);
		}
	}
}

void renderTop(const Forecast *fc, float anim) {
	const CurrentWx *wx = &fc->now;
	int wifi = (int)osGetWifiStrength();   // 0-3 bars (0 = weak/disconnected)
	const u32 wifiOff = C2D_Color32(0xFF, 0xFF, 0xFF, 0x33);
	const char *cityName = g_cities[g_active].name;

	long sunrise = fc->n_days > 0 ? fc->days[0].sunrise : 0;
	long sunset = fc->n_days > 0 ? fc->days[0].sunset : 0;
	
	if (!wx->ok) {
		drawGradient(SCREEN_TOP_W, SCREEN_H,
			C2D_Color32(0x2b, 0x2f, 0x3a, 0xFF), C2D_Color32(0x40, 0x45, 0x52, 0xFF));
		drawText(16, 12, 0.8f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), "%s", cityName);
		drawWifi(372, 30, wifi, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), wifiOff);
		if (!wx->err[0]) {   // no result yet
			drawText(16, 110, 0.7f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), "%s", tr("Lade Wetter...", "Loading weather..."));
			return;
		}
		drawText(16, 110, 0.7f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), "%s", tr("Fehler:", "Error:"));
		drawText(16, 134, 0.6f, C2D_Color32(0xCF, 0xD6, 0xE0, 0xFF),
			"%s", wx->err);
		if (wifi == 0)
			drawText(16, 164, 0.5f, C2D_Color32(0xFF, 0xC8, 0xC8, 0xFF), "%s", tr("Kein WLAN-Signal", "No WiFi signal"));
		drawText(16, 200, 0.5f, C2D_Color32(0xCF, 0xD6, 0xE0, 0xFF), "%s", tr("X = erneut versuchen", "X = retry"));
		return;
	}

	Theme th = themeFor(wx->weather_code, wx->is_day, wx->time, sunrise, sunset);
	drawGradient(SCREEN_TOP_W, SCREEN_H, th.skyTop, th.skyBottom);
	drawBackgroundEffects(anim, wx->is_day);

	float iconX = 312.0f;
	float iconY = 92.0f;
	
	float sunX = 0.0f;
	float sunY = 0.0f;
	
	if (sunrise > 0 && sunset > sunrise) {
		if (wx->is_day) {
			float progress = (float)(wx->time - sunrise) / (float)(sunset - sunrise);
			if (progress < 0.0f) progress = 0.0f;
			if (progress > 1.0f) progress = 1.0f;
			sunX = 100.0f + progress * 250.0f;
			sunY = 150.0f - 100.0f * sinf(progress * 3.14159f);
		} else {
			long prev_sunset, next_sunrise;
			if (wx->time < sunrise) {
				prev_sunset = sunrise - 10 * 3600; // rough guess
				next_sunrise = sunrise;
			} else {
				prev_sunset = sunset;
				if (fc->n_days > 1 && fc->days[1].sunrise > 0) {
					next_sunrise = fc->days[1].sunrise;
				} else {
					next_sunrise = sunset + 10 * 3600; // rough guess
				}
			}
			float progress = (float)(wx->time - prev_sunset) / (float)(next_sunrise - prev_sunset);
			if (progress < 0.0f) progress = 0.0f;
			if (progress > 1.0f) progress = 1.0f;
			sunX = 100.0f + progress * 250.0f;
			sunY = 150.0f - 100.0f * sinf(progress * 3.14159f);
		}
	}

	drawText(16, 12, 0.8f, th.textPrimary, "%s", cityName);
	if (g_nCities > 1)
		drawText(350, 14, 0.45f, th.textSecondary, "%d/%d", g_active + 1, g_nCities);
	drawWifi(372, 30, wifi, th.textPrimary, wifiOff);
	if (g_stale) {
		char stamp[24];
		fmtStamp(wx->time, fc->utc_offset, stamp, sizeof(stamp));
		drawText(16, 34, 0.42f, th.textPrimary, tr("Abruf fehlgeschlagen - Stand %s", "Update failed - data from %s"), stamp);
	}
	
	// Entrance animation for icon based on how long it's been active.
	// Since we don't track state here, we'll just use a subtle hover.
	iconDraw(wx->weather_code, wx->is_day, iconX, iconY, sunX, sunY, 52.0f, anim, (float)wx->wind);

	u32 hole = lerpColor(th.skyTop, th.skyBottom, 0.29f);
	drawBigTemp(18, 52, 62.0f, th.textPrimary, hole, tDisp(wx->temp));

	drawText(20, 132, 0.8f, th.textPrimary, "%s", wmoText(wx->weather_code, wx->is_day));
	drawText(20, 164, 0.5f, th.textSecondary, tr("Gefühlt %d%s", "Feels like %d%s"), tDisp(wx->feels), tU());
	drawText(16, 194, 0.52f, th.textSecondary, tr("Luftf.: %d%%   Wind: %d %s %s", "Humidity: %d%%   Wind: %d %s %s"),
		(int)lround(wx->humidity), wDisp(wx->wind), wU(), windDir(wx->wind_dir));
	drawText(16, 216, 0.52f, th.textSecondary, tr("Regen: %.1f mm   UV: %d", "Rain: %.1f mm   UV: %d"), wx->precip, wx->uv);
}

// --- Bottom tabs ---------------------------------------------------------------
static void tabToday(const Forecast *fc, float x_off, float alpha) {
	const u32 white = applyAlpha(C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), alpha);
	const u32 faint = applyAlpha(C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF), alpha);
	drawTextAlpha(14 + x_off, 12, 0.7f, white, alpha, "%s", tr("Heute", "Today"));
	if (fc->n_days < 1) { drawTextAlpha(14 + x_off, 70, 0.5f, faint, alpha, "%s", tr("Keine Daten", "No data")); return; }
	const DayWx *d = &fc->days[0];
	char a[8], b[8];
	fmtHM(d->sunrise, fc->utc_offset, a, sizeof(a));
	fmtHM(d->sunset,  fc->utc_offset, b, sizeof(b));
	drawTextAlpha(14 + x_off, 56,   0.55f, faint, alpha, "%s", tr("Höchst / Tiefst", "High / Low"));
	drawTextAlpha(170 + x_off, 56,  0.55f, white, alpha, "%d\xC2\xB0 / %d\xC2\xB0", tDisp(d->tmax), tDisp(d->tmin));
	drawTextAlpha(14 + x_off, 88,   0.55f, faint, alpha, "%s", tr("Regenwahrsch.", "Chance of rain"));
	drawTextAlpha(170 + x_off, 88,  0.55f, white, alpha, "%d%%", d->precip_prob);
	drawTextAlpha(14 + x_off, 120,  0.55f, faint, alpha, "%s", tr("Sonnenaufgang", "Sunrise"));
	drawTextAlpha(170 + x_off, 120, 0.55f, white, alpha, "%s", a);
	drawTextAlpha(14 + x_off, 152,  0.55f, faint, alpha, "%s", tr("Sonnenuntergang", "Sunset"));
	drawTextAlpha(170 + x_off, 152, 0.55f, white, alpha, "%s", b);
}

static void tabHourly(const Forecast *fc, float x_off, float alpha) {
	const u32 white = applyAlpha(C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), alpha);
	const u32 faint = applyAlpha(C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF), alpha);
	const u32 rain  = applyAlpha(C2D_Color32(0x57, 0xB2, 0xF2, 0xFF), alpha);
	const u32 bar   = applyAlpha(C2D_Color32(0x33, 0x5d, 0x86, 0xFF), alpha);
	const u32 line  = applyAlpha(C2D_Color32(0xFF, 0xC8, 0x4a, 0xFF), alpha);
	drawTextAlpha(14 + x_off, 10, 0.7f, white, alpha, "%s", tr("Stündlich", "Hourly"));

	int n = fc->n_hours; if (n > 24) n = 24;
	if (n <= 0) { drawTextAlpha(14 + x_off, 70, 0.5f, faint, alpha, "%s", tr("Keine Daten", "No data")); return; }

	float x0 = 16 + x_off, colW = (SCREEN_BOT_W - 32) / (float)(n > 1 ? n - 1 : 1);
	float baseY = 178, graphTop = 58, graphH = 94;

	// Keep the curve above the rain labels: they sit on top of the bars.
	for (int i = 0; i < n; i += 3) {
		const HourWx *h = &fc->hours[i];
		float labelH = (h->precip_mm > 0.0) ? 24.0f : (h->precip_prob >= 20) ? 12.0f : 0.0f;
		if (labelH == 0.0f) continue;
		float room = baseY - (h->precip_prob / 100.0f) * 46.0f - labelH - 6.0f - graphTop;
		if (room < graphH) graphH = room;
	}

	double tmn = 1e9, tmx = -1e9;
	for (int i = 0; i < n; i++) {
		if (fc->hours[i].temp < tmn) tmn = fc->hours[i].temp;
		if (fc->hours[i].temp > tmx) tmx = fc->hours[i].temp;
	}
	double range = tmx - tmn; if (range < 1.0) range = 1.0;

	for (int i = 0; i < n; i++) {
		const HourWx *h = &fc->hours[i];
		float cx = x0 + i * colW;
		float bh = (h->precip_prob / 100.0f) * 46.0f;
		if (bh > 1.0f) C2D_DrawRectSolid(cx - 3, baseY - bh, 0.0f, 6, bh, bar);

		// Only label every 3rd column to avoid crowding
		if (i % 3 == 0) {
			float textY = baseY - bh - 10;  // start just above bar
			if (h->precip_mm > 0.0f) {
				// Show mm amount above probability
				drawTextAlpha(cx - 9, textY - 12, 0.30f, white, alpha, "%.1fmm", h->precip_mm);
				if (h->precip_prob >= 20) {
					drawTextAlpha(cx - 11, textY, 0.32f, rain, alpha, "%d%%", h->precip_prob);
				}
			} else if (h->precip_prob >= 20) {
				drawTextAlpha(cx - 11, textY, 0.32f, rain, alpha, "%d%%", h->precip_prob);
			}

			char hm[8];
			fmtHM(h->t, fc->utc_offset, hm, sizeof(hm));
			drawTextAlpha(cx - 9, baseY + 6, 0.40f, faint, alpha, "%.2s", hm);
		}
	}

	C2D_DrawLine(8 + x_off, baseY, faint, SCREEN_BOT_W - 8 + x_off, baseY, faint, 1.0f, 0.0f);

	float px = 0, py = 0;
	for (int i = 0; i < n; i++) {
		float cx = x0 + i * colW;
		float ty = graphTop + (float)(1.0 - (fc->hours[i].temp - tmn) / range) * graphH;
		if (i > 0) C2D_DrawLine(px, py, line, cx, ty, line, 2.5f, 0.0f);
		px = cx; py = ty;
	}
	for (int i = 0; i < n; i++) {
		float cx = x0 + i * colW;
		float ty = graphTop + (float)(1.0 - (fc->hours[i].temp - tmn) / range) * graphH;
		C2D_DrawCircleSolid(cx, ty, 0.0f, 2.5f, line);
		if (i % 3 == 0) {
			drawTextAlpha(cx - 10, ty - 19, 0.40f, white, alpha, "%d\xC2\xB0", tDisp(fc->hours[i].temp));
		}
	}
}

static void tabDaily(const Forecast *fc, float x_off, float alpha) {
	const u32 white = applyAlpha(C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), alpha);
	const u32 faint = applyAlpha(C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF), alpha);
	drawTextAlpha(14 + x_off, 10, 0.7f, white, alpha, "%s", tr("7 Tage", "7 Days"));
	int n = fc->n_days;
	if (n <= 0) { drawTextAlpha(14 + x_off, 70, 0.5f, faint, alpha, "%s", tr("Keine Daten", "No data")); return; }
	float y0 = 38, rowH = (196 - y0) / 7.0f;
	for (int i = 0; i < n; i++) {
		const DayWx *d = &fc->days[i];
		float y = y0 + i * rowH;
		drawTextAlpha(14 + x_off, y, 0.5f, white, alpha, "%s", (i == 0) ? tr("Heute", "Today") : weekday(d->day, fc->utc_offset));
		// Need to apply alpha to icon draw somehow, but it's hard. We can just skip or draw it if alpha is high enough
		if(alpha > 0.1f) {
			iconDraw(d->code, 1, 96 + x_off, y + rowH * 0.4f, 0.0f, 0.0f, rowH * 0.42f, 0.0f, 0.0f);
		}
		drawTextAlpha(150 + x_off, y, 0.5f, white, alpha, "%d\xC2\xB0", tDisp(d->tmax));
		drawTextAlpha(190 + x_off, y, 0.5f, faint, alpha, "%d\xC2\xB0", tDisp(d->tmin));
		drawTextAlpha(250 + x_off, y, 0.5f, faint, alpha, "%d%%", d->precip_prob);
	}
}

static u32 aqiColor(int aqi) {
	if (aqi < 0)    return C2D_Color32(0x8a, 0x97, 0xa8, 0xFF);
	if (aqi <= 20)  return C2D_Color32(0x4c, 0xc1, 0x6a, 0xFF);
	if (aqi <= 40)  return C2D_Color32(0xa8, 0xc8, 0x4c, 0xFF);
	if (aqi <= 60)  return C2D_Color32(0xe6, 0xc2, 0x3c, 0xFF);
	if (aqi <= 80)  return C2D_Color32(0xe6, 0x8a, 0x3c, 0xFF);
	if (aqi <= 100) return C2D_Color32(0xe0, 0x4c, 0x4c, 0xFF);
	return C2D_Color32(0xa0, 0x3c, 0x8c, 0xFF);
}

static void drawPm(float x, float y, u32 color, float alpha, double v) {
	if (v < 0) drawTextAlpha(x, y, 0.5f, color, alpha, "%s", tr("k. A.", "n/a"));
	else       drawTextAlpha(x, y, 0.5f, color, alpha, "%.1f", v);
}

static void tabAir(const Forecast *fc, float x_off, float alpha) {
	const u32 white = applyAlpha(C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), alpha);
	const u32 faint = applyAlpha(C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF), alpha);

	drawTextAlpha(14 + x_off, 10, 0.7f, white, alpha, "%s", tr("Luftqualität", "Air Quality"));
	const AirWx *a = &fc->air;
	if (!a->ok) { drawTextAlpha(14 + x_off, 70, 0.5f, faint, alpha, "%s", tr("Nicht verfügbar", "Not available")); return; }
	
	drawTextAlpha(14 + x_off, 48, 0.55f, faint, alpha, "EU AQI");
	u32 qc = applyAlpha(aqiColor(a->eu_aqi), alpha);
	C2D_DrawRectSolid(100 + x_off, 46, 0.0f, 60, 24, qc);
	if (a->eu_aqi >= 0) drawTextAlpha(110 + x_off, 48, 0.55f, white, alpha, "%d", a->eu_aqi);
	drawTextAlpha(170 + x_off, 48, 0.55f, white, alpha, "%s", aqiLabel(a->eu_aqi));

	drawTextAlpha(14 + x_off, 80, 0.5f, faint, alpha, "PM2.5");
	drawPm(100 + x_off, 80, white, alpha, a->pm25);
	drawTextAlpha(14 + x_off, 100, 0.5f, faint, alpha, "PM10");
	drawPm(100 + x_off, 100, white, alpha, a->pm10);

	drawTextAlpha(14 + x_off, 132, 0.55f, faint, alpha, "%s", tr("Pollen", "Pollen"));
	drawTextAlpha(14 + x_off, 152,  0.46f, faint, alpha, "%s", tr("Gräser", "Grass"));
	drawTextAlpha(150 + x_off, 152, 0.46f, white, alpha, "%s", pollenLevel(a->grass));
	drawTextAlpha(14 + x_off, 172,  0.46f, faint, alpha, "%s", tr("Birke", "Birch"));
	drawTextAlpha(150 + x_off, 172, 0.46f, white, alpha, "%s", pollenLevel(a->birch));
	drawTextAlpha(14 + x_off, 192,  0.46f, faint, alpha, "%s", tr("Beifuß", "Mugwort"));
	drawTextAlpha(150 + x_off, 192, 0.46f, white, alpha, "%s", pollenLevel(a->mugwort));
}

static void tabCities(float x_off, float alpha) {
	const u32 white  = applyAlpha(C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF), alpha);
	const u32 faint  = applyAlpha(C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF), alpha);
	const u32 accent = applyAlpha(C2D_Color32(0x6f, 0xb0, 0xf0, 0xFF), alpha);
	const u32 del    = applyAlpha(C2D_Color32(0xe0, 0x6c, 0x6c, 0xFF), alpha);
	drawTextAlpha(14 + x_off, 10, 0.7f, white, alpha, "%s", tr("Städte", "Cities"));

	for (int i = 0; i < g_nCities; i++) {
		float y = CITY_Y0 + i * CITY_ROWH;
		if (i == g_active)
			C2D_DrawRectSolid(8 + x_off, y - 2, 0.0f, 304, CITY_ROWH - 2, applyAlpha(C2D_Color32(0x2f, 0x80, 0xd6, 0x55), alpha));
		drawTextAlpha(16 + x_off, y, 0.5f, (i == g_active) ? white : faint, alpha, "%s", g_cities[i].name);
		if (g_nCities > 1) drawTextAlpha(290 + x_off, y, 0.5f, del, alpha, "X");
	}
	if (g_nCities < MAX_CITIES)
		drawTextAlpha(16 + x_off, CITY_Y0 + g_nCities * CITY_ROWH, 0.5f, accent, alpha, "%s", tr("+ Stadt hinzufügen", "+ Add city"));
	else
		drawTextAlpha(16 + x_off, CITY_Y0 + g_nCities * CITY_ROWH, 0.42f, faint, alpha, tr("Liste voll (max %d)", "List full (max %d)"), MAX_CITIES);
}

static void renderSettings(float offset_y) {
	const u32 white  = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
	const u32 faint  = C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF);
	const u32 accent = C2D_Color32(0x6f, 0xb0, 0xf0, 0xFF);
	const u32 pill   = C2D_Color32(0x2f, 0x80, 0xd6, 0xFF);

	float oy = offset_y;

	drawText(14, 10 + oy, 0.7f, white, "%s", tr("Einstellungen", "Settings"));

	drawText(14, 40 + oy, 0.5f, faint, "%s", tr("Temperatur", "Temperature"));
	C2D_DrawRectSolid(210, 36 + oy, 0.0f, 60, 24, pill);
	drawText(224, 40 + oy, 0.5f, white, "%s", g_unitF ? "\xC2\xB0""F" : "\xC2\xB0""C");

	drawText(14, 70 + oy, 0.5f, faint, "%s", tr("Wind", "Wind"));
	C2D_DrawRectSolid(210, 66 + oy, 0.0f, 60, 24, pill);
	drawText(218, 70 + oy, 0.5f, white, "%s", g_windMs ? "m/s" : "km/h");

	drawText(14, 100 + oy, 0.5f, faint, "%s", tr("Sprache", "Language"));
	C2D_DrawRectSolid(210, 96 + oy, 0.0f, 60, 24, pill);
	drawText(228, 100 + oy, 0.5f, white, "%s", g_lang == LANG_DE ? "DE" : "EN");

	drawText(14, 130 + oy, 0.5f, accent, "%s", tr("Standort per IP hinzufügen", "Add location by IP"));

	drawText(14, 160 + oy, 0.5f, accent, "%s", tr("Über / Credits", "About / Credits"));
}

static void renderCredits(float offset_y) {
	const u32 white  = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
	const u32 faint  = C2D_Color32(0xB8, 0xC4, 0xD4, 0xFF);
	const u32 accent = C2D_Color32(0x6f, 0xb0, 0xf0, 0xFF);
	const u32 dim    = C2D_Color32(0x8a, 0x97, 0xa8, 0xFF);

	float oy = offset_y;

	drawText(14, 8 + oy,   0.7f,  white, "Meteo3DS");
	drawText(150, 22 + oy, 0.42f, faint, "v" APP_VERSION);
	drawText(14, 44 + oy,  0.42f, faint, "%s", tr("Wetter-App für den 3DS", "Weather app for the 3DS"));

	drawText(14, 70 + oy,   0.46f, faint, "%s", tr("Autor", "Author"));
	drawText(110, 70 + oy,  0.46f, white, "xPsycho999");

	drawText(14, 92 + oy,  0.44f, faint, "GitHub");
	drawText(14, 110 + oy, 0.40f, accent, "github.com/xPsycho999/Meteo3DS");

	drawText(14, 134 + oy,  0.46f, faint, "%s", tr("Daten", "Data"));
	drawText(110, 134 + oy, 0.46f, white, "Open-Meteo");

	drawText(14, 156 + oy,  0.46f, faint, "%s", tr("Lizenz", "License"));
	drawText(110, 156 + oy, 0.46f, white, "GPL-3.0");

	drawText(14, 188 + oy, 0.34f, dim, "%s", tr("B / Tippen = zurück", "B / tap = back"));
}

static void drawTab(Tab t, const Forecast *fc, float x_off, float alpha) {
	switch (t) {
		case TAB_TODAY:  tabToday(fc, x_off, alpha);  break;
		case TAB_HOURLY: tabHourly(fc, x_off, alpha); break;
		case TAB_DAILY:  tabDaily(fc, x_off, alpha);  break;
		case TAB_AIR:    tabAir(fc, x_off, alpha);    break;
		case TAB_CITIES: tabCities(x_off, alpha);     break;
		default: break;
	}
}

void renderBottom(const Forecast *fc, bool loading, float anim) {
	const u32 white = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
	const u32 dim   = C2D_Color32(0x8a, 0x97, 0xa8, 0xFF);

	// Settings offset animation
	static AnimFloat settingsAnim = {0.0f, 0.0f, 0.0f};
	settingsAnim.target = g_settingsOpen ? 1.0f : 0.0f;
	settingsAnim.val += (settingsAnim.target - settingsAnim.val) * 0.25f;

	static AnimFloat creditsAnim = {0.0f, 0.0f, 0.0f};
	creditsAnim.target = g_creditsOpen ? 1.0f : 0.0f;
	creditsAnim.val += (creditsAnim.target - creditsAnim.val) * 0.25f;

	// Tab Slide Animation
	static int current_drawn_tab = TAB_TODAY;
	static int previous_drawn_tab = -1;
	static float tab_anim = 1.0f;
	
	if (current_drawn_tab != (int)g_tab) {
		previous_drawn_tab = current_drawn_tab;
		current_drawn_tab = (int)g_tab;
		tab_anim = 0.0f;
	}
	tab_anim += (1.0f - tab_anim) * 0.3f;

	if (settingsAnim.val > 0.01f) {
		float offset_y = (1.0f - settingsAnim.val) * 240.0f;
		if (creditsAnim.val > 0.01f) {
			float c_offset_y = offset_y + (1.0f - creditsAnim.val) * 240.0f;
			renderCredits(c_offset_y);
		} else {
			renderSettings(offset_y);
		}
	} else if (fc->now.ok || g_tab == TAB_CITIES) {
		if (tab_anim < 0.99f && previous_drawn_tab != -1) {
			int dir = (current_drawn_tab > previous_drawn_tab) ? 1 : -1;
			float alpha1 = 1.0f - tab_anim;
			float alpha2 = tab_anim;
			float offset1 = -dir * tab_anim * 20.0f;
			float offset2 = dir * (1.0f - tab_anim) * 20.0f;
			
			if (alpha1 > 0.01f && previous_drawn_tab >= 0 && previous_drawn_tab < TAB_COUNT) {
				drawTab((Tab)previous_drawn_tab, fc, offset1, alpha1);
			}
			if (alpha2 > 0.01f && current_drawn_tab >= 0 && current_drawn_tab < TAB_COUNT) {
				drawTab((Tab)current_drawn_tab, fc, offset2, alpha2);
			}
		} else {
			if (current_drawn_tab >= 0 && current_drawn_tab < TAB_COUNT) {
				drawTab((Tab)current_drawn_tab, fc, 0.0f, 1.0f);
			}
		}
	} else {
		drawText(14, 12, 0.7f, white, "Meteo3DS");
		if (g_status[0]) drawText(14, 70, 0.5f, dim, "%s", g_status);
	}

	if (loading) drawSpinner(300, 16, 12, anim, white);

	float by = 208, bh = 32, bw = SCREEN_BOT_W / (float)TAB_COUNT;
	const char *labels[TAB_COUNT] = {
		tr("Heute", "Today"), tr("Stündl.", "Hourly"), tr("7 Tage", "7 Days"),
		tr("Luft", "Air"), tr("Städte", "Cities")
	};
	for (int i = 0; i < TAB_COUNT; i++) {
		bool active = (g_tab == (Tab)i);
		u32 bg = active ? C2D_Color32(0x2f, 0x80, 0xd6, 0xFF) : C2D_Color32(0x26, 0x2f, 0x3d, 0xFF);
		C2D_DrawRectSolid(i * bw + 1, by, 0.0f, bw - 2, bh, bg);
		drawText(i * bw + 5, by + 9, 0.38f, active ? white : dim, "%s", labels[i]);
	}
}
