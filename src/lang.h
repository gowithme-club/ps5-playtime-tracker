/* The language of the payload's own notifications.
 *
 * The console's language: main.c reads it with sceSystemServiceParamGetInt
 * (parameter 1) at start and with every heartbeat, so a change in the
 * settings shows in the next one. gwm_lang_of maps the system's code to one
 * of the languages in messages.h; English (UK), French (Canada) and Spanish
 * (Latin America) share English's, French's and Spanish's. Arabic, written
 * right to left, and any code not listed get English. The tile's page
 * follows the browser with the same list (assets/page.html).
 *
 * GWM_TR picks a string from messages.h; a language without one gets the
 * English. Both are pure and covered by a host test.
 */

#ifndef GWM_LANG_H
#define GWM_LANG_H

enum
{
	GWM_LANG_EN, GWM_LANG_RU, GWM_LANG_JA, GWM_LANG_FR, GWM_LANG_ES, GWM_LANG_DE, GWM_LANG_IT,
	GWM_LANG_NL, GWM_LANG_PT, GWM_LANG_KO, GWM_LANG_ZH_HANT, GWM_LANG_ZH_HANS, GWM_LANG_FI,
	GWM_LANG_SV, GWM_LANG_DA, GWM_LANG_NB, GWM_LANG_PL, GWM_LANG_PT_BR, GWM_LANG_TR, GWM_LANG_CS,
	GWM_LANG_HU, GWM_LANG_EL, GWM_LANG_RO, GWM_LANG_TH, GWM_LANG_VI, GWM_LANG_ID, GWM_LANG_UK,
	GWM_LANG_COUNT
};

/* For the log, as BCP 47 tags. */
static const char *const gwm_lang_tags[GWM_LANG_COUNT] = {
	"en", "ru", "ja", "fr", "es", "de", "it", "nl", "pt", "ko", "zh-Hant", "zh-Hans", "fi", "sv",
	"da", "nb", "pl", "pt-BR", "tr", "cs", "hu", "el", "ro", "th", "vi", "id", "uk",
};

/* The system's codes, 0 to 30, in its order. */
static const unsigned char gwm_lang_by_code[] = {
	GWM_LANG_JA, GWM_LANG_EN, GWM_LANG_FR, GWM_LANG_ES, GWM_LANG_DE, GWM_LANG_IT, GWM_LANG_NL,
	GWM_LANG_PT, GWM_LANG_RU, GWM_LANG_KO, GWM_LANG_ZH_HANT, GWM_LANG_ZH_HANS, GWM_LANG_FI,
	GWM_LANG_SV, GWM_LANG_DA, GWM_LANG_NB, GWM_LANG_PL, GWM_LANG_PT_BR,
	GWM_LANG_EN,  /* 18, English (UK) */
	GWM_LANG_TR,
	GWM_LANG_ES,  /* 20, Spanish (Latin America) */
	GWM_LANG_EN,  /* 21, Arabic: right to left */
	GWM_LANG_FR,  /* 22, French (Canada) */
	GWM_LANG_CS, GWM_LANG_HU, GWM_LANG_EL, GWM_LANG_RO, GWM_LANG_TH, GWM_LANG_VI, GWM_LANG_ID,
	GWM_LANG_UK,
};

/* The system's code for Russian. */
#define GWM_SYSTEM_LANG_RU 8

static int gwm_lang = GWM_LANG_EN;

static int gwm_lang_of(int system_code)
{
	if(system_code < 0 || system_code >= (int)sizeof(gwm_lang_by_code)) return GWM_LANG_EN;
	return gwm_lang_by_code[system_code];
}

#include "messages.h"

static const char *gwm_tr(int id)
{
	const char *s = gwm_strings[id][gwm_lang];
	return s ? s : gwm_strings[id][GWM_LANG_EN];
}

#define GWM_TR(id) gwm_tr(GWM_S_##id)

#endif /* GWM_LANG_H */
