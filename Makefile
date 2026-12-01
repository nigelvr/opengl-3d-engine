CXX := g++
CXXFLAGS := -g -fPIC -I/usr/include/stb -std=c++20 -Wall -MMD -MP
QT_CFLAGS := $(shell pkg-config --cflags Qt6Gui Qt6OpenGL 2>/dev/null)
QT_LIBS := $(shell pkg-config --libs Qt6Gui Qt6OpenGL 2>/dev/null)
LDLIBS := $(QT_LIBS) -lGL -lGLEW -lstb

SRC := camera.cpp input_handler.cpp main.cpp engine_scene.cpp common.cpp shader.cpp renderable.cpp world.cpp
OBJ := $(SRC:.cpp=.o)
TARGET := opengl_lighting
TEST := tests/camera_mouse_test

.PHONY: all clean test check-qt
all: $(TARGET)

check-qt:
	@pkg-config --exists Qt6Gui Qt6OpenGL || \
		(echo "Qt 6 development packages Qt6Gui and Qt6OpenGL are required." >&2; exit 1)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDLIBS)

$(OBJ): Makefile

%.o: %.cpp | check-qt
	$(CXX) $(CXXFLAGS) $(QT_CFLAGS) -c $< -o $@

$(TEST): tests/camera_mouse_test.cpp input_handler.cpp input_handler.h camera.cpp camera.h common.cpp common.h Makefile | check-qt
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) $(QT_CFLAGS) $(filter %.cpp,$^) -o $@ $(QT_LIBS)

test: $(TEST)
	./$(TEST)

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) $(TARGET) $(TEST) tests/camera_mouse_test.d

-include $(OBJ:.o=.d)
