CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -I./errors -I./iterator -I./set
TARGET = app.exe

SRCS = main.cpp \
       iterator/const_iterator.hpp \
       set/set.hpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)