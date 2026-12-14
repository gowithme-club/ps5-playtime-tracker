#include "check.h"
#include "reply.h"

/* The conversions of a printf format, in order: "%.80s\n%s" gives "%.80s%s". */
static void conversions(const char *fmt, char *out, size_t size)
{
	size_t n = 0;
	for(const char *p = fmt; *p; p++)
	{
		if(*p != '%') continue;
		const char *q = p + 1;
		while(*q && !strchr("sd%", *q)) q++;
		if(!*q) break;
		for(const char *c = p; c <= q && n + 1 < size; c++) out[n++] = *c;
		p = q;
	}
	out[n] = 0;
}

static int lines(const char *s)
{
	int n = 0;
	for(; *s; s++) n += *s == '\n';
	return n;
}

int main(void)
{
	char want[64], got[64], span[GOWITHME_SPAN_LEN], text[256];
	char title[81];

	/* Every message in every language, with English's conversions and lines. */
	for(int id = 0; id < GOWITHME_S_COUNT; id++)
	{
		const char *en = gowithme_strings[id][GOWITHME_LANG_EN];
		CHECK(en != NULL);
		conversions(en, want, sizeof(want));
		for(int l = 0; l < GOWITHME_LANG_COUNT; l++)
		{
			const char *s = gowithme_strings[id][l];
			if(!s)
			{
				fprintf(stderr, "string %d: no %s\n", id, gowithme_lang_tags[l]);
				gowithme_failures++;
				continue;
			}
			conversions(s, got, sizeof(got));
			if(strcmp(got, want) || lines(s) != lines(en))
			{
				fprintf(stderr, "string %d in %s: \"%s\" against \"%s\"\n", id, gowithme_lang_tags[l], s, en);
				gowithme_failures++;
			}
		}
	}

	/* The system's codes. */
	CHECK(gowithme_lang_of(GOWITHME_SYSTEM_LANG_RU) == GOWITHME_LANG_RU);
	CHECK(gowithme_lang_of(0) == GOWITHME_LANG_JA);
	CHECK(gowithme_lang_of(1) == GOWITHME_LANG_EN && gowithme_lang_of(18) == GOWITHME_LANG_EN);
	CHECK(gowithme_lang_of(3) == GOWITHME_LANG_ES && gowithme_lang_of(20) == GOWITHME_LANG_ES);
	CHECK(gowithme_lang_of(2) == GOWITHME_LANG_FR && gowithme_lang_of(22) == GOWITHME_LANG_FR);
	CHECK(gowithme_lang_of(7) == GOWITHME_LANG_PT && gowithme_lang_of(17) == GOWITHME_LANG_PT_BR);
	CHECK(gowithme_lang_of(10) == GOWITHME_LANG_ZH_HANT && gowithme_lang_of(11) == GOWITHME_LANG_ZH_HANS);
	CHECK(gowithme_lang_of(21) == GOWITHME_LANG_AR);
	CHECK(gowithme_lang_of(30) == GOWITHME_LANG_UK);
	CHECK(gowithme_lang_of(31) == GOWITHME_LANG_EN && gowithme_lang_of(-1) == GOWITHME_LANG_EN);
	CHECK(sizeof(gowithme_lang_by_code) == 31);

	/* The longest texts fit their buffers in every language: a duration of
	 * a hundred thousand hours, an 80-byte title. */
	memset(title, 'x', 80);
	title[80] = 0;
	for(gowithme_lang = 0; gowithme_lang < GOWITHME_LANG_COUNT; gowithme_lang++)
	{
		int n = snprintf(span, sizeof(span), GOWITHME_TR(SPAN_HMIN), 99999LL, 59LL);
		CHECK(n > 0 && n < (int)sizeof(span));
		CHECK(snprintf(text, sizeof(text), GOWITHME_TR(GAME_TOTAL), title, span, span) < (int)sizeof(text));
		CHECK(snprintf(text, sizeof(text), GOWITHME_TR(SESSIONS_PLAYED), 99999LL, span) < (int)sizeof(text));
		CHECK(snprintf(text, sizeof(text), GOWITHME_TR(PAIR_CODE), "042", "917") < (int)sizeof(text));
	}
	gowithme_lang = GOWITHME_LANG_EN;

	return gowithme_report("lang");
}
