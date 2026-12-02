# Post Analytics SDK for C++

CredVault's C++17 client sends server-side events to a Post Analytics project.

## Requirements

- CMake 3.20 or newer
- libcurl
- nlohmann-json 3.10 or newer

## Install from GitHub with CMake

Add the SDK to your CMake project with `FetchContent`:

```cmake
include(FetchContent)
FetchContent_Declare(
    post_analytics_cpp
    GIT_REPOSITORY https://github.com/CREDVAULTHQ/post-analytics-cpp.git
    GIT_TAG v0.1.0
)
FetchContent_MakeAvailable(post_analytics_cpp)
target_link_libraries(your_app PRIVATE CredVault::post_analytics)
```

Alternatively, build and install this project with CMake, then use
`find_package(PostAnalyticsCpp CONFIG REQUIRED)` and link
`CredVault::post_analytics`.

## Send an event

```cpp
#include <post_analytics/client.hpp>

post_analytics::Client post(project_key, "https://post.credvault.net");
post.capture("invoice_paid", customer_id, {{"amount", amount}});
```

Keep the project key in server-side configuration. The SDK sends events to
`/i/v0/e/` and requests feature flags from `/flags/?v=2`.

See the included `LICENSE` for the package terms.
