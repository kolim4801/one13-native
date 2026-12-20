// P-2a: exercise the production profiler with a synthetic clock and real heap calls.
#include "ja2n_profile.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#if defined(__SANITIZE_ADDRESS__)
#define JA2N_PROFILE_TEST_ASAN 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define JA2N_PROFILE_TEST_ASAN 1
#endif
#endif

namespace {
constexpr uint64_t kReportUs = 5000000;
uint64_t now_us = 1000000;
sem_t worker_start, worker_done;

void check(bool ok, const char *message) {
  if (ok) return;
  std::printf("FAIL: %s\n", message);
  std::exit(EXIT_FAILURE);
}

void allocate(unsigned batches) {
  for (unsigned i = 0; i < batches; ++i) {
    void *p = std::malloc(16);
    void *q = std::calloc(2, 16);
    check(p && q, "malloc and calloc");
    p = std::realloc(p, 64);
    check(p != nullptr, "realloc");
    std::free(q);
    std::free(p);
  }
}

void wait_for(sem_t &ready) {
  int result;
  do {
    result = sem_wait(&ready);
  } while (result == -1 && errno == EINTR);
  check(result == 0, "wait for semaphore");
}

void *worker(void *) {
  check(sem_post(&worker_done) == 0, "signal worker ready");
  wait_for(worker_start);
  allocate(3);
  check(sem_post(&worker_done) == 0, "signal worker allocations complete");
  wait_for(worker_start);  // Defer thread teardown until both reports are captured.
  return nullptr;
}

void expect_report(FILE *log, const char *allocation_fields) {
  char line[512];
  check(std::fgets(line, sizeof line, log) != nullptr, "missing profile line");
  std::fputs(line, stdout);
  const char prefix[] = "[ja2n] profile: 5.0 s loops 0.2/s ";
  check(std::strncmp(line, prefix, sizeof prefix - 1) == 0, "expected one GameLoop in a 5 s window");
  const char *fields = std::strstr(line, " allocs ");
  check(fields && std::strcmp(fields, allocation_fields) == 0, allocation_fields);
}
} // namespace

extern "C" int __wrap_clock_gettime(clockid_t clock, timespec *ts) {
  check(clock == CLOCK_MONOTONIC, "expected monotonic profile clock");
  ts->tv_sec = now_us / 1000000;
  ts->tv_nsec = (now_us % 1000000) * 1000;
  return 0;
}

int main() {
  check(setenv("JA2N_PROFILE", "1", 1) == 0, "enable profiler");
  check(unsetenv("JA2N_ALLOCTRACE") == 0, "clear inherited allocation tracing");
  int capture[2];
  check(pipe(capture) == 0, "create log pipe");
  const int saved_stderr = dup(STDERR_FILENO);
  check(saved_stderr >= 0 && dup2(capture[1], STDERR_FILENO) >= 0, "capture stderr");
  close(capture[1]);

  pthread_t thread;
  check(sem_init(&worker_start, 0, 0) == 0, "initialize worker start semaphore");
  check(sem_init(&worker_done, 0, 0) == 0, "initialize worker completion semaphore");
  check(pthread_create(&thread, nullptr, worker, nullptr) == 0, "create allocation worker");
  wait_for(worker_done);

  ja2n_prof_init();
  check(ja2n_prof_on(), "profiler enabled");
  allocate(2);             // 6 before dispatch
  ja2n_prof_loop_begin();
  allocate(1);             // 3 inside dispatch on the main thread
  check(sem_post(&worker_start) == 0, "start worker allocations");
  wait_for(worker_done);   // 9 on the worker while the main thread is inside dispatch
  ja2n_prof_loop(2000);
  allocate(4);             // 12 after dispatch

  now_us += kReportUs;
  ja2n_prof_tick();
  ja2n_prof_loop_begin();
  ja2n_prof_loop(2000);
  now_us += kReportUs;
  ja2n_prof_tick();

  check(std::fflush(stderr) == 0 && dup2(saved_stderr, STDERR_FILENO) >= 0, "finish log capture");
  close(saved_stderr);
  check(sem_post(&worker_start) == 0 && pthread_join(thread, nullptr) == 0, "join allocation worker");
  sem_destroy(&worker_start);
  sem_destroy(&worker_done);

  FILE *log = fdopen(capture[0], "r");
  check(log != nullptr, "open captured profile log");
#if defined(__GLIBC__) && !defined(JA2N_NO_MALLOC_COUNT) && !defined(JA2N_PROFILE_TEST_ASAN)
  expect_report(log, " allocs 30.0/loop (6/s) in-loop 3.0/loop\n");
  expect_report(log, " allocs 0.0/loop (0/s) in-loop 0.0/loop\n");
#else
  expect_report(log, " allocs n/a\n");
  expect_report(log, " allocs n/a\n");
#endif
  check(std::fgetc(log) == EOF && std::feof(log), "expected exactly two profile reports");
  std::fclose(log);
}
