# C++ Tracy

## How to add Tracy

- `git clone https://github.com/wolfpld/tracy` to root of repo
- add in CMakeLists.txt

```bash
add_executable(${PROJECT_NAME} src/main.cpp tracy/public/TracyClient.cpp)
target_include_directories(${PROJECT_NAME} PRIVATE tracy/public)
target_link_libraries(${PROJECT_NAME} PRIVATE TracyClient)
```

- add in the .cpp

```cpp
#include <tracy/Tracy.hpp>

void func() {
	{
		ZoneScopedN("HeavyProcessing");
		ZoneColor(tracy::Color::Red); // Color code it red!
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
}

```

## What to do with Tracy

- See how long certain logic flow takes
- Compare threads performance while running in parallel

## Screenshots & Success Run

- Using `ZoneScoped` with no name, will just show the function name, or in this case a lambda (nice for quick prototyping)

![alt text](docs/image-3.png)

- Showing HeavyProcessing as a red colored box (duration of this is randomized)

![alt text](docs/image-1.png)

- Showing detailed statistics regarding a certain thread, including how many times occured, duration mean, line in code

![alt text](docs/image-2.png)

- Using TracyPlot to draw the sinewave in realtime

![alt text](docs/image.png)

- POV of console

```bash
"tracy-project/bin/msvc/Debug/tracy_project.exe"
Starting interesting ticker...
Tick 1...
Tick 2...
Tick 3...
Tick 4...
Tick 5...

...

Tick 215...
Tick 216...
Tick 217...
Tick 218...
Tick 219...
Tick 220...
Tick 221...
Done.
```

## Reference

Here resource(s) I recommend to learn about it

[![Watch the video](https://img.youtube.com/vi/ghXk3Bk5F2U/0.jpg)](https://youtu.be/ghXk3Bk5F2U)
