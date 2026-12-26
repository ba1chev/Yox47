CXX := g++
CXXFLAGS := -std=c++17 -Wall -I. -MMD -MP

TARGET := build/yox47
SRCS := $(shell find src -name "*.cpp")
OBJS := $(SRCS:%.cpp=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $^ -o $@

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

-include $(OBJS:.o=.d)

.PHONY: all run clean
