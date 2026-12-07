// JA2 Native Port: language data check (BACKLOG H-10, D-040). Own code.
//   ja2n-langcheck detect <data_dir> [manifest_dir]     classify each language set (default manifests/lang)
//   ja2n-langcheck make <lang> <marker> <data_dir> <relpath>...   print a manifest with real hashes
// Manifests carry hashes and file names only, never data. Generate filled manifests from the user's own
// copy into vm/scratch/ first; commit hashes only after review (H-10/H-13).
// Build: c++ -std=c++17 -I src/platform tools/ja2n-langcheck.cpp src/platform/ja2n_lang.cpp
//        src/platform/ja2n_sha256.cpp src/platform/path_ci.cpp -o ja2n-langcheck
#include "ja2n_lang.h"
#include "ja2n_sha256.h"
#include "path_ci.h"
#include <cstdio>
#include <cstring>

int main(int argc, char **argv) {
  if (argc >= 3 && !strcmp(argv[1], "detect")) {
    int verified = 0;
    for (const ja2n::LangResult &r : ja2n::detect_languages(argv[2], argc > 3 ? argv[3] : "manifests/lang")) {
      printf("%s: %s\n", r.lang.c_str(), ja2n::lang_status_name(r.status));
      for (const std::string &n : r.notes) printf("  %s\n", n.c_str());
      verified += r.status == ja2n::LangStatus::Verified;
    }
    printf("en: base (English data is the base layer, not a manifest)\n");
    return verified > 1 ? 3 : 0; // more than one verified set in one data dir: ambiguous profile
  }
  if (argc >= 6 && !strcmp(argv[1], "make")) {
    printf("# ja2n language manifest v1 (hashes and names only)\nlang=%s\nmarker=%s\n", argv[2], argv[3]);
    int rc = 0;
    for (int i = 5; i < argc; ++i) {
      std::string h = ja2n::sha256_file(ja2_ci_path(std::string(argv[4]) + "/" + argv[i]));
      if (h.empty()) { fprintf(stderr, "cannot read %s\n", argv[i]); rc = 1; h = "-"; }
      printf("%s %s\n", h.c_str(), argv[i]);
    }
    return rc;
  }
  fprintf(stderr, "usage: %s detect <data_dir> [manifest_dir] | make <lang> <marker> <data_dir> <relpath>...\n", argv[0]);
  return 2;
}
