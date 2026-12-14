/* The language of the payload's own notifications.
 *
 * The console's language: main.c reads it with sceSystemServiceParamGetInt
 * (parameter 1) at start and with every heartbeat, so a change in the
 * settings shows in the next one. gowithme_lang_of maps the system's code to one
 * of the languages in messages.h; English (UK), French (Canada) and Spanish
 * (Latin America) share English's, French's and Spanish's; a code not
 * listed gets English. The tile's page follows the browser with the same
 * list (assets/page.html).
 *
 * GOWITHME_TR picks a string from messages.h; a language without one gets the
 * English. Both are pure and covered by a host test.
 */

#ifndef GOWITHME_LANG_H
#define GOWITHME_LANG_H

enum
{
	GOWITHME_LANG_EN, GOWITHME_LANG_RU, GOWITHME_LANG_JA, GOWITHME_LANG_FR, GOWITHME_LANG_ES, GOWITHME_LANG_DE, GOWITHME_LANG_IT,
	GOWITHME_LANG_NL, GOWITHME_LANG_PT, GOWITHME_LANG_KO, GOWITHME_LANG_ZH_HANT, GOWITHME_LANG_ZH_HANS, GOWITHME_LANG_FI,
	GOWITHME_LANG_SV, GOWITHME_LANG_DA, GOWITHME_LANG_NB, GOWITHME_LANG_PL, GOWITHME_LANG_PT_BR, GOWITHME_LANG_TR, GOWITHME_LANG_CS,
	GOWITHME_LANG_HU, GOWITHME_LANG_EL, GOWITHME_LANG_RO, GOWITHME_LANG_TH, GOWITHME_LANG_VI, GOWITHME_LANG_ID, GOWITHME_LANG_UK,
	GOWITHME_LANG_AR, GOWITHME_LANG_COUNT
};

/* For the log, as BCP 47 tags. */
static const char *const gowithme_lang_tags[GOWITHME_LANG_COUNT] = {
	"en", "ru", "ja", "fr", "es", "de", "it", "nl", "pt", "ko", "zh-Hant", "zh-Hans", "fi", "sv",
	"da", "nb", "pl", "pt-BR", "tr", "cs", "hu", "el", "ro", "th", "vi", "id", "uk", "ar",
};

/* The system's codes, 0 to 30, in its order. */
static const unsigned char gowithme_lang_by_code[] = {
	GOWITHME_LANG_JA, GOWITHME_LANG_EN, GOWITHME_LANG_FR, GOWITHME_LANG_ES, GOWITHME_LANG_DE, GOWITHME_LANG_IT, GOWITHME_LANG_NL,
	GOWITHME_LANG_PT, GOWITHME_LANG_RU, GOWITHME_LANG_KO, GOWITHME_LANG_ZH_HANT, GOWITHME_LANG_ZH_HANS, GOWITHME_LANG_FI,
	GOWITHME_LANG_SV, GOWITHME_LANG_DA, GOWITHME_LANG_NB, GOWITHME_LANG_PL, GOWITHME_LANG_PT_BR,
	GOWITHME_LANG_EN,  /* 18, English (UK) */
	GOWITHME_LANG_TR,
	GOWITHME_LANG_ES,  /* 20, Spanish (Latin America) */
	GOWITHME_LANG_AR,
	GOWITHME_LANG_FR,  /* 22, French (Canada) */
	GOWITHME_LANG_CS, GOWITHME_LANG_HU, GOWITHME_LANG_EL, GOWITHME_LANG_RO, GOWITHME_LANG_TH, GOWITHME_LANG_VI, GOWITHME_LANG_ID,
	GOWITHME_LANG_UK,
};

/* The system's code for Russian. */
#define GOWITHME_SYSTEM_LANG_RU 8

static int gowithme_lang = GOWITHME_LANG_EN;

static int gowithme_lang_of(int system_code)
{
	if(system_code < 0 || system_code >= (int)sizeof(gowithme_lang_by_code)) return GOWITHME_LANG_EN;
	return gowithme_lang_by_code[system_code];
}

#include "messages.h"

static const char *gowithme_tr(int id)
{
	const char *s = gowithme_strings[id][gowithme_lang];
	return s ? s : gowithme_strings[id][GOWITHME_LANG_EN];
}

#define GOWITHME_TR(id) gowithme_tr(GOWITHME_S_##id)

#endif /* GOWITHME_LANG_H */
