CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -Ierrors -Igeometry -Iinterface
SDL_FLAGS = `sdl2-config --cflags --libs`

OUT_DIR = out
TARGET = app.exe

SRCS = $(shell find . -name "*.cpp" -not -path "./$(OUT_DIR)/*")
OBJS = $(patsubst %.cpp, $(OUT_DIR)/%.o, $(SRCS))

.PHONY: all clean

all: $(OUT_DIR) $(TARGET)

$(OUT_DIR):
	mkdir -p $@

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(SDL_FLAGS)

$(OUT_DIR)/%.o: %.cpp | $(OUT_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(SDL_FLAGS) -c $< -o $@

clean:
	rm -rf $(OUT_DIR) $(TARGET)