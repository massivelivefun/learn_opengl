ifeq ($(OS),Windows_NT)
	detected_OS := Windows
	LIBS := -lglfw3 -lgdi32 -lopengl32 -limm32
	TARGET := app.exe
	CLEAN_CMD := del /f /q $(TARGET)
else
	UNAME_S := $(shell uname -s)
	ifeq ($(UNAME_S),Darwin)
		detected_OS := macOS
		LIBS := -lglfw3 -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
		TARGET := app
		DSYM_MOVE := @mkdir -p build && rm -rf build/$(TARGET).dSYM && mv $(TARGET).dSYM build/
		CLEAN_CMD := rm -rf $(TARGET) build/$(TARGET).dSYM
	else
		detected_OS := Linux
		LIBS := -lglfw3 -lGL -lX11 -lpthread -lXrandr -lXi -ldl
		TARGET := app
		CLEAN_CMD := rm -f $(TARGET)
	endif
endif

CXX          := g++
CXX_FLAGS    := -std=c++17 -Wall -Wextra -g

SRC_DIR      := src
GLAD_SRC     := glad/src/glad.c
INCLUDE_DIRS := -Iinclude -Iglad/include -Iglfw-3.4/include
LIB_DIR      := -L./lib

SRCS         := $(wildcard $(SRC_DIR)/*.cpp) $(GLAD_SRC)

all: $(TARGET)
	@echo "Built $(TARGET) for $(detected_OS)"

$(TARGET): $(SRCS)
	$(CXX) $(CXX_FLAGS) $(INCLUDE_DIRS) $(LIB_DIR) $^ -o $@ $(LIBS)
	$(DSYM_MOVE)

clean:
	$(CLEAN_CMD)

.PHONY: all clean
