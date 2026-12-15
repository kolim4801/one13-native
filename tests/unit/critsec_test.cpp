#include <cassert>
#include <cstdlib>
#include <thread>
#include <vector>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include "win_api.h"

// 1) Single-thread recursive EnterCriticalSection + TryEnterCriticalSection + matching LeaveCriticalSection + DeleteCriticalSection
static void test_single_thread_recursive() {
	CRITICAL_SECTION cs;
	InitializeCriticalSection(&cs);

	EnterCriticalSection(&cs);
	EnterCriticalSection(&cs);
	BOOL ok = TryEnterCriticalSection(&cs);
	assert(ok != 0);

	LeaveCriticalSection(&cs);
	LeaveCriticalSection(&cs);
	LeaveCriticalSection(&cs);

	DeleteCriticalSection(&cs);
}

// 2) Cross-thread exclusion + zero-init global/local CRITICAL_SECTION ({}) without InitializeCriticalSection
static CRITICAL_SECTION g_zero_cs{};

static void test_cross_thread_and_zero_init() {
	CRITICAL_SECTION local_zero_cs{};

	std::atomic<int> counter{0};
	auto work = [&](CRITICAL_SECTION *cs) {
		for (int i = 0; i < 50; ++i) {
			EnterCriticalSection(cs);
			int val = counter.load(std::memory_order_relaxed);
			counter.store(val + 1, std::memory_order_relaxed);
			LeaveCriticalSection(cs);
		}
	};

	std::thread t1(work, &g_zero_cs);
	std::thread t2(work, &g_zero_cs);
	t1.join();
	t2.join();
	assert(counter.load() == 100);

	counter.store(0);
	std::thread t3(work, &local_zero_cs);
	std::thread t4(work, &local_zero_cs);
	t3.join();
	t4.join();
	assert(counter.load() == 100);

	DeleteCriticalSection(&g_zero_cs);
	DeleteCriticalSection(&local_zero_cs);
}

// 3) Delete-while-held lifecycle: Thread A acquires cs, notifies Thread B via condition/atomic flag;
// Thread B calls DeleteCriticalSection(&cs) while Thread A still holds the lock, then Thread A
// executes critical work and calls LeaveCriticalSection(&cs) cleanly without crash/UAF/leak.
static void test_delete_while_held() {
	CRITICAL_SECTION cs;
	InitializeCriticalSection(&cs);

	std::mutex mu;
	std::condition_variable cv;
	bool thread_a_held = false;
	bool thread_b_deleted = false;
	std::atomic<bool> work_done{false};

	std::thread thread_a([&]() {
		EnterCriticalSection(&cs);
		{
			std::lock_guard<std::mutex> lock(mu);
			thread_a_held = true;
		}
		cv.notify_all();

		{
			std::unique_lock<std::mutex> lock(mu);
			cv.wait(lock, [&]() { return thread_b_deleted; });
		}

		work_done.store(true);
		LeaveCriticalSection(&cs);
	});

	std::thread thread_b([&]() {
		{
			std::unique_lock<std::mutex> lock(mu);
			cv.wait(lock, [&]() { return thread_a_held; });
		}

		DeleteCriticalSection(&cs);

		{
			std::lock_guard<std::mutex> lock(mu);
			thread_b_deleted = true;
		}
		cv.notify_all();
	});

	thread_a.join();
	thread_b.join();
	assert(work_done.load() == true);
}

// 4) Multi-thread stress loop repeatedly initializing, entering/try-entering, leaving, and deleting
// shared CRITICAL_SECTION objects concurrently across threads.
static void test_multi_thread_stress() {
	constexpr int NUM_SECTIONS = 8;
	constexpr int NUM_THREADS = 8;
	constexpr int ITERATIONS = 200;

	CRITICAL_SECTION cs_array[NUM_SECTIONS];
	for (int i = 0; i < NUM_SECTIONS; ++i) {
		InitializeCriticalSection(&cs_array[i]);
	}

	std::vector<std::thread> threads;
	threads.reserve(NUM_THREADS);

	for (int t = 0; t < NUM_THREADS; ++t) {
		threads.emplace_back([&, t]() {
			for (int iter = 0; iter < ITERATIONS; ++iter) {
				int idx = (t + iter) % NUM_SECTIONS;
				CRITICAL_SECTION *cs = &cs_array[idx];

				if ((iter % 3) == 0) {
					if (TryEnterCriticalSection(cs)) {
						LeaveCriticalSection(cs);
					}
				} else {
					EnterCriticalSection(cs);
					LeaveCriticalSection(cs);
				}

				if ((iter % 50) == 0 && t == 0) {
					DeleteCriticalSection(cs);
				}
			}
		});
	}

	for (auto &th : threads) {
		th.join();
	}

	for (int i = 0; i < NUM_SECTIONS; ++i) {
		DeleteCriticalSection(&cs_array[i]);
	}
}

static void exercise_deep_nesting_overflow() {
	constexpr int N = 24;
	CRITICAL_SECTION cs[N];
	for (int i = 0; i < N; ++i) {
		InitializeCriticalSection(&cs[i]);
		EnterCriticalSection(&cs[i]);
	}
	// Leave index 5 out-of-order while overflow (>16) is active, then acquire & release another.
	LeaveCriticalSection(&cs[5]);
	CRITICAL_SECTION extra{};
	EnterCriticalSection(&extra);
	LeaveCriticalSection(&extra);
	DeleteCriticalSection(&extra);
	for (int i = N - 1; i >= 0; --i) {
		if (i != 5) {
			LeaveCriticalSection(&cs[i]);
		}
		DeleteCriticalSection(&cs[i]);
	}
}

static CRITICAL_SECTION g_atexit_cs;
static void test_atexit_cs_cleanup() {
	EnterCriticalSection(&g_atexit_cs);
	if (TryEnterCriticalSection(&g_atexit_cs)) {
		LeaveCriticalSection(&g_atexit_cs);
	}
	LeaveCriticalSection(&g_atexit_cs);
	DeleteCriticalSection(&g_atexit_cs);
	// Also exercise >16 overflow + cleanup during atexit after TLS destructors ran.
	exercise_deep_nesting_overflow();
}

int main() {
	test_single_thread_recursive();
	test_cross_thread_and_zero_init();
	test_delete_while_held();
	test_multi_thread_stress();
	exercise_deep_nesting_overflow();
	// Trigger overflow on main thread before exit so CsOverflowCleanup arms & runs before atexit.
	CRITICAL_SECTION main_prime[20]{};
	for (int i = 0; i < 20; ++i) {
		EnterCriticalSection(&main_prime[i]);
	}
	for (int i = 19; i >= 0; --i) {
		LeaveCriticalSection(&main_prime[i]);
		DeleteCriticalSection(&main_prime[i]);
	}
	std::atexit(test_atexit_cs_cleanup);
	return 0;
}
