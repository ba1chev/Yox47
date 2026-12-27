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

# make run FILE=tests/programs/hanoi.txt
run: $(TARGET)
	./$(TARGET) $(FILE)

test: $(TARGET)
	./tests/run.sh

clean:
	rm -rf build

-include $(OBJS:.o=.d)

.PHONY: all run test clean
