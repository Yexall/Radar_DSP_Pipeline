# ==============================================================================
# 									Makefile
# ==============================================================================

# Compilation flags
# -std=c++17: Target C++17 standard
# -Wall -Wextra: Enable rich warning alerts
# -Iinclude: Automatically look inside the 'include' directory for header files
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# VPATH tells 'make' to automatically search these directories for source/header files
VPATH = src include

# List of object files needed (Notice: No paths required here!)
OBJS = main.o radar_config.o

# The final executable name
TARGET = radar

all: $(TARGET)

radar: $(OBJS)
	g++ $(CXXFLAGS) $(OBJS) -o $(TARGET)

main.o: main.cpp radar_config.hpp
	g++ $(CXXFLAGS) -c src/main.cpp -o main.o

radar_config.o: radar_config.cpp radar_config.hpp
	g++ $(CXXFLAGS) -c src/radar_config.cpp -o radar_config.o

clean:
	rm -f *.o $(TARGET)