#ifndef JA2C_INSTALL_INT_H
#define JA2C_INSTALL_INT_H

#include "ja2c_install.h"

bool ja2c_copy_tree_filtered(const char* src_dir, const char* dst_dir, bool skip_exes,
                             bool skip_data_slfs, bool only_if_missing, bool link_files,
                             int* out_copied);
bool ja2c_copy_lib_tree(const char* src_dir, const char* dst_dir);
bool ja2c_install_base_slfs_and_lang(const Ja2InstallOpts* opts, const char* orig_root,
                                     const char* lang, const char* game_dir,
                                     char* err, size_t errsz);
void ja2c_install_imp_and_plusai(const Ja2InstallOpts* opts, const char* game_dir);
bool ja2c_install_ub_base(const Ja2InstallOpts* opts, const char* game_dir,
                          char* err, size_t errsz);

#endif /* JA2C_INSTALL_INT_H */
