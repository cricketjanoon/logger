# Logger Library

A C++ logging wrapper library built on top of Quill.

## Building

```bash
# install the quill first
git clone https://github.com/odygrd/quill.git
cd quill
mkdir build
cd build
cmake ..
make install

# build and install the logger
mkdir build
cd build
cmake ..
cmake --build .
```

## Installation

```bash
make install
```

## Usage in Other Projects

After installation, other projects can use this library with:

```cmake
find_package(logger REQUIRED)

target_link_libraries(your_target
    logger::logger
)
```

Then in your C++ code:

```cpp
#include <logger/logger.hpp>

int main() {
    logger::Logger::getInstance().initialize("myapp.log");
    
    LOGGER_INFO("Application started");
    LOGGER_WARNING("This is a warning");
    LOGGER_ERROR("This is an error");
    
    return 0;
}
```

