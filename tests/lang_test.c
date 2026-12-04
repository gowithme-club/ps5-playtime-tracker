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
	char want[64], got[64], span[GWM_SPAN_LEN], text[256];
	char title[81];

	/* Every message in every language, with English's conversions and lines. */
	for(int id = 0; id < GWM_S_COUNT; id++)
	{
		const char *en = gwm_strings[id][GWM_LANG_EN];
		CHECK(en != NULL);
		conversions(en, want, sizeof(want));
		for(int l = 0; l < GWM_LANG_COUNT; l++)
		{
			const char *s = gwm_strings[id][l];
			if(!s)
			{
				fprintf(stderr, "string %d: no %s\n", id, gwm_lang_tags[l]);
				gwm_failures++;
				continue;
			}
			conversions(s, got, sizeof(got));
			if(strcmp(got, want) || lines(s) != lines(en))
			{
				fprintf(stderr, "string %d in %s: \"%s\" against \"%s\"\n", id, gwm_lang_tags[l], s, en);
				gwm_failures++;
			}
		}
	}

	/* The system's codes. */
	CHECK(gwm_lang_of(GWM_SYSTEM_LANG_RU) == GWM_LANG_RU);
	CHECK(gwm_lang_of(0) == GWM_LANG_JA);
	CHECK(gwm_lang_of(1) == GWM_LANG_EN && gwm_lang_of(18) == GWM_LANG_EN);
	CHECK(gwm_lang_of(3) == GWM_LANG_ES && gwm_lang_of(20) == GWM_LANG_ES);
	CHECK(gwm_lang_of(2) == GWM_LANG_FR && gwm_lang_of(22) == GWM_LANG_FR);
	CHECK(gwm_lang_of(7) == GWM_LANG_PT && gwm_lang_of(17) == GWM_LANG_PT_BR);
	CHECK(gwm_lang_of(10) == GWM_LANG_ZH_HANT && gwm_lang_of(11) == GWM_LANG_ZH_HANS);
	CHECK(gwm_lang_of(21) == GWM_LANG_EN);   /* Arabic */
	CHECK(gwm_lang_of(30) == GWM_LANG_UK);
	CHECK(gwm_lang_of(31) == GWM_LANG_EN && gwm_lang_of(-1) == GWM_LANG_EN);
	CHECK(sizeof(gwm_lang_by_code) == 31);

	/* The longest texts fit their buffers in every language: a duration of
	 * a hundred thousand hours, an 80-byte title. */
	memset(title, 'x', 80);
	title[80] = 0;
	for(gwm_lang = 0; gwm_lang < GWM_LANG_COUNT; gwm_lang++)
	{
		int n = snprintf(span, sizeof(span), GWM_TR(SPAN_HMIN), 99999LL, 59LL);
		CHECK(n > 0 && n < (int)sizeof(span));
		CHECK(snprintf(text, sizeof(text), GWM_TR(GAME_TOTAL), title, span, span) < (int)sizeof(text));
		CHECK(snprintf(text, sizeof(text), GWM_TR(SESSIONS_PLAYED), 99999LL, span) < (int)sizeof(text));
		CHECK(snprintf(text, sizeof(text), GWM_TR(PAIR_CODE), "042", "917") < (int)sizeof(text));
	}
	gwm_lang = GWM_LANG_EN;

	return gwm_report("lang");
}
