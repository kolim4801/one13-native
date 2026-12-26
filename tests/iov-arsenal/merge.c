#include "ja2c_iov.h"
int main(int argc, char **argv) {
    return !(argc == 7 && ja2c_iov_merge(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]));
}
