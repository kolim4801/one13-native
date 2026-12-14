// ja2_main_posix.cpp - native process entry: forwards to the game's WinMain (sgp.cpp).
// Phase B replaces this with src/platform/sdl_main.cpp (PLAN). The wide command line is read
// separately via GetCommandLineW (win_api_posix.cpp).
#include "win_api.h"
#if defined(JA2_NATIVE) && defined(JA2EDITOR)
#include "aimnas_sector_recipe.h"
#endif
#ifdef JA2_SDL
#include "input_settings.h"
#include "pad_mapper.h"
#include "path_ci.h"
#endif
#include <string>
#include <cstdio>
#include <cstring>
#include <csignal>
#include <cstdlib>
#ifndef _WIN32
#include <unistd.h>
#else
#include <direct.h>
#define getcwd _getcwd
#endif
// glibc only: musl's optional libexecinfo would need -lexecinfo (review P2)
#if defined(__GLIBC__) && defined(__has_include)
#if __has_include(<execinfo.h>)
#include <execinfo.h>
#define JA2N_CRASH_BT 1
#endif
#endif

#ifndef _WIN32
// Fatal-signal handler: print a raw backtrace to stderr (map with addr2line -e ja2 -f -C <offsets>), then
// re-raise with the default action so the exit status stays 128+sig. Diagnoses intermittent crashes in
// scripted runs where no core is kept (P-1). backtrace() is not strictly async-signal-safe; main() calls it
// once up front so libgcc's unwinder is loaded before any crash (no dlopen/malloc in the handler).
static void ja2n_fatal_signal(int sig)
{
	static const char msg[] = "[ja2n] fatal signal, backtrace:\n";
	ssize_t r = write(2, msg, sizeof(msg) - 1); (void)r;
#ifdef JA2N_CRASH_BT
	void *frames[64];
	int n = backtrace(frames, 64);
	backtrace_symbols_fd(frames, n, 2);
#endif
	struct sigaction dfl; // async-signal-safe reset (SA_RESETHAND already did it; belt and braces)
	memset(&dfl, 0, sizeof(dfl));
	dfl.sa_handler = SIG_DFL;
	sigaction(sig, &dfl, NULL);
	raise(sig); // SA_NODEFER: delivered here, not after the handler returns
}
#endif

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR pCommandLine, int sCommandShow);

int main(int argc, char **argv)
{
	ja2n_set_cmdline(argc, argv);
	// BACKLOG A-17 acceptance: ./ja2 --version exits 0 without touching game data
	if (argc > 1 && (!strcmp(argv[1], "--version") || !strcmp(argv[1], "-V")))
	{
#if defined(__aarch64__) || defined(_M_ARM64)
		const char *arch = "aarch64";
#elif defined(__x86_64__) || defined(_M_X64)
		const char *arch = "x86_64";
#else
		const char *arch = "unknown";
#endif
		printf("ja2 native port of JA2 1.13 r7609 (%s, built " __DATE__ ")\n", arch);
#ifdef JA2_PLUS_AI
		puts("Tactical AI Plus (credits: sevenfm/Ja2_AI & travnik/Ja2_AI_travnik)");
#endif
		// LEGAL.md section 4 disclaimer (project name pending, LEGAL Q3a)
		puts("Unofficial, non-commercial fan project. Not affiliated with, endorsed by, or sponsored by THQ Nordic,\n"
		     "Strategy First, Sir-Tech, or any other rights holder of Jagged Alliance. \"Jagged Alliance\" and related\n"
		     "names are trademarks of their respective owners, used only to describe compatibility. Contains no game\n"
		     "data; you need your own legally purchased copy of Jagged Alliance 2. The engine is a derivative of the\n"
		     "Jagged Alliance 2 source code released by Strategy First Inc. in 2004 under the SFI Source Code License\n"
		     "Agreement (see LICENSE); non-commercial use only.");
		return 0;
	}
#ifdef JA2_SDL
	if (argc > 1 && !strcmp(argv[1], "--input-settings"))
		return ja2n_input_settings(ja2_ci_path("Ja2.ini").c_str(), argc - 2, argv + 2);
#endif
#ifndef _WIN32
	{
		struct sigaction sa;
		memset(&sa, 0, sizeof(sa));
		sa.sa_handler = ja2n_fatal_signal;
		sa.sa_flags = SA_RESETHAND | SA_NODEFER;
		const int sigs[] = { SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT };
		for (int s : sigs) sigaction(s, &sa, NULL);
#ifdef JA2N_CRASH_BT
		void *warm[2]; (void)backtrace(warm, 2);
#endif
	}
#endif
	std::string cmd;
	const bool buildH13 = argc > 1 && !strcmp(argv[1], "--build-aimnas-h13");
	const bool buildH14 = argc > 1 && !strcmp(argv[1], "--build-aimnas-h14");
	const bool buildH15 = argc > 1 && !strcmp(argv[1], "--build-aimnas-h15");
	const bool buildI14 = argc > 1 && !strcmp(argv[1], "--build-aimnas-i14");
	const bool buildI14B1 = argc > 1 && !strcmp(argv[1], "--build-aimnas-i14-b1");
	const bool buildBatch = argc > 1 && !strcmp(argv[1], "--build-aimnas-batch");
	if (buildH13 || buildH14 || buildH15 || buildI14 || buildI14B1 || buildBatch)
	{
#if defined(JA2_NATIVE) && defined(JA2EDITOR)
		if (argc != 3)
		{
			if (buildBatch)
				fprintf(stderr, "usage: ja2 --build-aimnas-batch <staging-directory>\n");
			else
				fprintf(stderr, "usage: ja2 %s <output-directory>/%s.dat\n", argv[1],
					buildH13 ? "H13" : buildH14 ? "H14" : buildH15 ? "H15" : buildI14 ? "I14" : "I14_b1");
			return 2;
		}
		if (buildBatch)
		{
			if (!ja2n_prepare_aimnas_batch(argv[2]))
				return 1;
		}
		else
		{
			const auto sector = buildH13 ? AimnasRecipeSector::H13 :
				buildH14 ? AimnasRecipeSector::H14 :
				buildH15 ? AimnasRecipeSector::H15 :
				buildI14 ? AimnasRecipeSector::I14 : AimnasRecipeSector::I14B1;
			if (!ja2n_prepare_aimnas_recipe(sector, argv[2]))
				return 1;
		}
		SetEnvironmentVariableA("JA2N_CAMPAIGN_ID", "tc-aimnas");
		SetEnvironmentVariableA("SDL_VIDEODRIVER", "dummy");
		SetEnvironmentVariableA("SDL_AUDIODRIVER", "dummy");
		SetEnvironmentVariableA("JA2N_RENDER_DRIVER", "software");
		SetEnvironmentVariableA("JA2N_NO_ERROR_DIALOG", "1");
		SetEnvironmentVariableA("JA2N_AUTOLOAD", nullptr);
		SetEnvironmentVariableA("JA2N_INPUT", nullptr);
		cmd = "-EDITOR";
		WinMain((HINSTANCE)(ULONG_PTR)0x1, NULL, &cmd[0], 1);
		return ja2n_aimnas_recipe_exit_status();
#else
		fprintf(stderr, "AIMNAS generation requires a native editor build\n");
		return 2;
#endif
	}
	for (int i = 1; i < argc; ++i)
	{
#ifdef JA2_SDL
		if (!strcmp(argv[i], "--pad-mapper"))
		{
			ja2n_pad_mapper_at_startup = true;
			continue;
		}
#endif
		// NG-1: --ngplus-export <slot> <file> loads save slot <slot> (0 = QuickSave), writes the New Game Plus
		// carry-over to <file> and exits (status 0 on success). Same as JA2N_AUTOLOAD + JA2N_NGPLUS_EXPORT +
		// JA2N_NGPLUS_EXIT; a 120 s JA2N_EXIT_AFTER_MS guard ends the run if the slot does not load.
		if (!strcmp(argv[i], "--ngplus-export"))
		{
			if (i + 2 >= argc || !argv[i + 1][0] || strspn(argv[i + 1], "0123456789") != strlen(argv[i + 1]) || !argv[i + 2][0])
			{
				fprintf(stderr, "usage: ja2 --ngplus-export <slot> <file>\n");
				return 2;
			}
			std::string out = argv[i + 2];
			char cwd[4096];
			bool is_abs = out[0] == '/' || out[0] == '\\' || (out.size() >= 2 && out[1] == ':');
			if (!is_abs && getcwd(cwd, sizeof(cwd))) out = std::string(cwd) + "/" + out;
			SetEnvironmentVariableA("JA2N_AUTOLOAD", argv[i + 1]);
			SetEnvironmentVariableA("JA2N_NGPLUS_EXPORT", out.c_str());
			SetEnvironmentVariableA("JA2N_NGPLUS_EXIT", "1");
			if (!getenv("JA2N_EXIT_AFTER_MS")) SetEnvironmentVariableA("JA2N_EXIT_AFTER_MS", "120000");
			i += 2;
			continue;
		}
		if (!strcmp(argv[i], "--ngplus-import"))
		{
			if (i + 1 >= argc || !argv[i + 1][0])
			{
				fprintf(stderr, "usage: ja2 --ngplus-import <file>\n");
				return 2;
			}
			std::string in = argv[i + 1];
			char cwd[4096];
			bool is_abs = in[0] == '/' || in[0] == '\\' || (in.size() >= 2 && in[1] == ':');
			if (!is_abs && getcwd(cwd, sizeof(cwd))) in = std::string(cwd) + "/" + in;
			SetEnvironmentVariableA("JA2N_NGPLUS_IMPORT", in.c_str());
			i += 1;
			continue;
		}
		if (!strcmp(argv[i], "--campaign-id") && i + 1 < argc && argv[i + 1][0])
		{
			SetEnvironmentVariableA("JA2N_CAMPAIGN_ID", argv[i + 1]);
			i += 1;
			continue;
		}
		if (!cmd.empty()) cmd += ' ';
		cmd += argv[i];
	}
	return WinMain((HINSTANCE)(ULONG_PTR)0x1, NULL, &cmd[0], 1 /*SW_SHOWNORMAL*/);
}
