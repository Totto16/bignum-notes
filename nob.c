#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_FOLDER "build/"

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    Cmd cmd = {0};
    Procs procs = {0};

    cmd_append(&cmd, "gcc");
    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-O3");
    cmd_append(&cmd, "-o", BUILD_FOLDER"fib-bigint");
    cmd_append(&cmd, "fib-bigint.c");
    if (!cmd_run(&cmd, .async = &procs)) return 1;

    cmd_append(&cmd, "gcc");
    cmd_append(&cmd, "-Wall");
    cmd_append(&cmd, "-Wextra");
    cmd_append(&cmd, "-O3");
    cmd_append(&cmd, "-o", BUILD_FOLDER"fib-gmp");
    cmd_append(&cmd, "fib-gmp.c");
    cmd_append(&cmd, "-lgmp");
    if (!cmd_run(&cmd, .async = &procs)) return 1;

    if (!procs_flush(&procs)) return 1;

    uint64_t begin, end;

    cmd_append(&cmd, "python3");
    cmd_append(&cmd, "./fib-py.py");
    begin = nob_nanos_since_unspecified_epoch();
    if (!cmd_run(&cmd, .stdout_path = BUILD_FOLDER"fib-py-output.txt")) return 1;
    end = nob_nanos_since_unspecified_epoch();
    printf("fib-py: Elapsed time: %lf secs\n", (double)(end - begin)/NOB_NANOS_PER_SEC);

    cmd_append(&cmd, BUILD_FOLDER"./fib-gmp");
    begin = nob_nanos_since_unspecified_epoch();
    if (!cmd_run(&cmd, .stdout_path = BUILD_FOLDER"fib-gmp-output.txt")) return 1;
    end = nob_nanos_since_unspecified_epoch();
    printf("fib-gmp: Elapsed time: %lf secs\n", (double)(end - begin)/NOB_NANOS_PER_SEC);

    cmd_append(&cmd, BUILD_FOLDER"./fib-bigint");
    begin = nob_nanos_since_unspecified_epoch();
    if (!cmd_run(&cmd, .stdout_path = BUILD_FOLDER"fib-bigint-output.txt")) return 1;
    end = nob_nanos_since_unspecified_epoch();
    printf("fib-bigint: Elapsed time: %lf secs\n", (double)(end - begin)/NOB_NANOS_PER_SEC);

    cmd_append(&cmd, "sha256sum");
    cmd_append(&cmd, BUILD_FOLDER"fib-py-output.txt");
    cmd_append(&cmd, BUILD_FOLDER"fib-gmp-output.txt");
    cmd_append(&cmd, BUILD_FOLDER"fib-bigint-output.txt");
    if (!cmd_run(&cmd)) return 1;

    return 0;
}
