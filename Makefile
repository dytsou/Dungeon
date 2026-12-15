# Specify the compiler
CC = g++

# Specify compiler flags
CFLAGS = -Wall -Wextra -std=c++11

# Specify the source files
SRCS = $(wildcard src/*.cpp)

# Specify the object files directory
OBJ_DIR = build/obj

# Specify the object files
OBJS = $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

# Specify the target executable
TARGET = dungeon

# Default target
all: $(TARGET)

# Create the object files directory
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compile source files into object files
$(OBJ_DIR)/%.o: src/%.cpp | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Link object files into the target executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

WEB_DIR = build/web
WEB_SRCS = $(filter-out src/Console.cpp,$(SRCS)) src/web/WebIO.cpp
WEB_DEPS = $(WEB_SRCS) $(wildcard src/*.h src/web/*.h) src/map.txt
WEB_CXX = em++
WEB_FLAGS = -std=c++11 -O2 \
	-sASYNCIFY -sASYNCIFY_STACK_SIZE=65536 \
	-sMODULARIZE=1 -sEXPORT_NAME=createDungeonModule \
	-sEXPORTED_RUNTIME_METHODS=UTF8ToString,stringToNewUTF8 \
	-sALLOW_MEMORY_GROWTH=1 \
	--embed-file src/map.txt@src/map.txt

web: $(WEB_DIR)/dungeon.js $(WEB_DIR)/index.html $(WEB_DIR)/app.js

$(WEB_DIR)/dungeon.js: $(WEB_DEPS)
	mkdir -p $(WEB_DIR)
	$(WEB_CXX) $(WEB_FLAGS) $(WEB_SRCS) -o $@

$(WEB_DIR)/index.html: web/index.html
	mkdir -p $(WEB_DIR)
	cp $< $@

$(WEB_DIR)/app.js: web/app.js
	mkdir -p $(WEB_DIR)
	cp $< $@

deploy:
	./scripts/deploy-web.sh

FORMAT_FILES = $(SRCS) $(wildcard src/*.h) src/web/WebIO.cpp src/web/WebIO.h

format:
	clang-format -i $(FORMAT_FILES)

lint:
	clang-tidy $(SRCS) -- -std=c++11

# Clean up object files, the target executable, and the object files directory
# (Windows sets OS=Windows_NT; use cmd builtins there, POSIX tools elsewhere)
ifeq ($(OS),Windows_NT)
clean:
	del /Q $(OBJ_DIR)\*.o
	rmdir $(OBJ_DIR)
else
clean:
	rm -f $(OBJ_DIR)/*.o
	rmdir $(OBJ_DIR)
endif
