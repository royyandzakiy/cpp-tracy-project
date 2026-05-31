#include <atomic>
#include <chrono>
#include <cmath>
#include <fmt/core.h>
#include <random>
#include <thread>
#include <tracy/Tracy.hpp>
#include <vector>

using namespace std::chrono_literals;

void worker_thread(std::atomic<bool> &running) {
	tracy::SetThreadName("TickerThread");

	std::default_random_engine generator;
	std::uniform_int_distribution<int> distribution(1, 50);
	int iteration = 0;

	while (running) {
		// 1. Named Zone with dynamic text
		ZoneScopedN("TickWork");
		char buf[32];
		sprintf(buf, "Iteration %d", iteration++);
		ZoneText(buf, strlen(buf)); // Shows the iteration in the zone info

		// 2. Add a Plot (Graph) to track a value over time
		double sine_val = std::sin(iteration * 0.1);
		TracyPlot("Sine Wave Logic", sine_val);

		{
			// 3. Nested Zones (shows hierarchy in Tracy)
			ZoneScopedN("SubTask: MathCrunch");
			double result = 0;
			for (int i = 0; i < 10000; ++i)
				result += std::atan(i);

			// 4. Messages (Log messages inside Tracy)
			TracyMessageL("Math crunch finished");
		}

		if (iteration % 5 == 0) {
			// 5. Conditional "Heavy" Work (shows spikes in the timeline)
			ZoneScopedN("HeavyProcessing");
			ZoneColor(tracy::Color::Red); // Color code it red!
			std::this_thread::sleep_for(std::chrono::milliseconds(distribution(generator)));
		}

		fmt::println("Tick {}...", iteration);
		std::this_thread::sleep_for(50ms);
	}
}

auto main() -> int {
	std::atomic<bool> running{true};

	fmt::println("Starting interesting ticker...");

	std::thread t(worker_thread, std::ref(running));
	std::thread t2([]() {
		// ZoneScoped;
		tracy::SetThreadName("NoNameThread");
		fmt::println("t2 start!");

		auto const start_time = std::chrono::steady_clock::now();
		while (1) {
			{
				ZoneScoped;
				fmt::println("Hi from t2!");
				std::this_thread::sleep_for(500ms);

				if (std::chrono::steady_clock::now() - start_time > 5s) {
					break;
				}
			}
		}
		fmt::println("t2 end!");
	});

	for (int i = 0; i < 1000; ++i) {
		// ZoneScopedN("MainLoop"); // Profile the main thread too!

		// 6. Memory profiling (if you use Tracy's allocators,
		// but we can manually mark events)
		if (i % 10 == 0) {
			ZoneScopedN("AllocationBurst");
			std::vector<int> dummy(1000, i);
			TracyMessage("Memory burst simulated", 21);
		}

		FrameMark;
		std::this_thread::sleep_for(16ms);

		if (i > 500)
			break;
	}

	running = false;
	t.join();
	t2.join();

	fmt::println("Done.");
	return 0;
}