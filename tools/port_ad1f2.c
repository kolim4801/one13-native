// port_ad1f2.c - mechanical A-D1f tranche 2 porter (D-016): replaces the single
// JA2_ASM_UNPORTED(); line of each function listed in tools/ad1f2_ports.txt inside
// src/Standard Gaming Platform/vobject_blitters.cpp with the section's port body.
// A marker is attributed to the function whose "BOOLEAN <name>(" definition line is
// the last one before it (any function, listed or not) — markers in unlisted
// functions are left untouched. Build: gcc -O2 -Wall -Wextra -o tools/port_ad1f2 tools/port_ad1f2.c
// Usage: tools/port_ad1f2 [vobject_blitters.cpp [ad1f2_ports.txt]]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 64

struct entry { char name[128]; char *body; size_t body_len; };

static char *slurp(const char *path, size_t *len)
{
	FILE *f = fopen(path, "rb");
	if (!f) { perror(path); exit(2); }
	fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
	if (n < 0) { perror("ftell"); exit(2); }
	char *buf = malloc((size_t)n + 1);
	if (!buf || fread(buf, 1, (size_t)n, f) != (size_t)n) { perror("read"); exit(2); }
	buf[n] = 0; fclose(f); *len = (size_t)n; return buf;
}

// memmem is GNU; keep it self-contained
static const char *find_in(const char *hay, size_t hay_len, const char *needle)
{
	size_t nl = strlen(needle);
	if (nl > hay_len) return NULL;
	for (size_t i = 0; i + nl <= hay_len; i++)
		if (hay[i] == needle[0] && memcmp(hay + i, needle, nl) == 0) return hay + i;
	return NULL;
}

static struct entry entries[MAX_ENTRIES];
static int n_entries;

static void parse_bodies(const char *path)
{
	size_t len; char *txt = slurp(path, &len);
	char *save = NULL;
	for (char *line = strtok_r(txt, "\n", &save); line; line = strtok_r(NULL, "\n", &save))
	{
		if (strncmp(line, "=== ", 4) == 0)
		{
			if (n_entries == MAX_ENTRIES) { fprintf(stderr, "too many entries\n"); exit(2); }
			snprintf(entries[n_entries].name, sizeof(entries[0].name), "%s", line + 4);
			entries[n_entries].body = NULL; entries[n_entries].body_len = 0;
			n_entries++;
		}
		else if (n_entries > 0 && (line[0] == '\t' || line[0] == '}'))
		{
			struct entry *e = &entries[n_entries - 1];
			size_t ll = strlen(line);
			char *nb = realloc(e->body, e->body_len + ll + 2);
			if (!nb) { perror("realloc"); exit(2); }
			e->body = nb;
			memcpy(e->body + e->body_len, line, ll);
			e->body_len += ll;
			e->body[e->body_len++] = '\n';
			e->body[e->body_len] = 0;
		}
	}
	free(txt);
}

// entry index of the function whose "BOOLEAN <name>(" definition line is the last one
// before offset, or -1 when that function is not in the table (marker must stay)
static int enclosing_entry(const char *txt, size_t hit)
{
	const char *p = NULL;
	for (const char *q = find_in(txt, hit, "\nBOOLEAN "); q && (size_t)(q - txt) < hit;
	     q = find_in(q + 1, hit - (size_t)(q - txt) - 1, "\nBOOLEAN "))
		p = q;
	if (!p) return -1;
	const char *nm = p + 1 + strlen("BOOLEAN ");
	const char *lp = strchr(nm, '(');
	if (!lp || lp > txt + hit) return -1;
	size_t nlen = (size_t)(lp - nm);
	for (int i = 0; i < n_entries; i++)
		if (strlen(entries[i].name) == nlen && memcmp(entries[i].name, nm, nlen) == 0) return i;
	return -1;
}

int main(int argc, char **argv)
{
	const char *src_path = argc > 1 ? argv[1] : "src/Standard Gaming Platform/vobject_blitters.cpp";
	const char *body_path = argc > 2 ? argv[2] : "tools/ad1f2_ports.txt";
	parse_bodies(body_path);
	size_t len; char *txt = slurp(src_path, &len);

	// each entry replaces at most one marker (functions are unique), so the output can
	// never grow by more than the summed body sizes plus the trailing NUL
	size_t extra = 64;
	for (int i = 0; i < n_entries; i++) extra += entries[i].body_len;
	size_t cap = len + extra;
	char *out = malloc(cap); size_t olen = 0;
	size_t pos = 0; int replaced = 0;
	const char *marker = "\tJA2_ASM_UNPORTED();";
	size_t marker_len = strlen(marker);

	while (pos < len)
	{
		const char *at = find_in(txt + pos, len - pos, marker);
		if (!at) { memcpy(out + olen, txt + pos, len - pos); olen += len - pos; break; }
		size_t hit = (size_t)(at - txt);
		int e = enclosing_entry(txt, hit);
		memcpy(out + olen, txt + pos, hit - pos); olen += hit - pos;
		// the file mixes CRLF (upstream) and LF (inserted ports): eat the line ending
		size_t end = hit + marker_len;
		if (end < len && txt[end] == '\r') ++end;
		if (end < len && txt[end] == '\n') ++end;
		if (e >= 0)
		{
			memcpy(out + olen, entries[e].body, entries[e].body_len);
			olen += entries[e].body_len;
			replaced++;
			printf("ported %s\n", entries[e].name);
		}
		else
		{
			memcpy(out + olen, txt + hit, end - hit);
			olen += end - hit;
		}
		pos = end;
	}

	FILE *f = fopen(src_path, "wb");
	if (!f) { perror(src_path); return 2; }
	if (fwrite(out, 1, olen, f) != olen) { perror("write"); return 2; }
	fclose(f);
	printf("%d/%d functions ported\n", replaced, n_entries);
	return replaced == n_entries ? 0 : 1;
}
