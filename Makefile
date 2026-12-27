CXX := g++
# without -fsigned-char a char has no negative values on Linux
CXXFLAGS := -std=c++17 -Wall -fsigned-char -I. -MMD -MP

TARGET := build/yox47
# linked to every compiled program
RUNTIME := build/libyox47.a
SRCS := $(shell find src -name "*.cpp")
OBJS := $(SRCS:%.cpp=build/%.o)

all: $(TARGET) $(RUNTIME)

$(TARGET): $(OBJS)
	$(CXX) $^ -o $@

$(RUNTIME): $(filter-out build/src/lang/main.o,$(OBJS))
	rm -f $@
	ar rcs $@ $^

build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# make run FILE=tests/programs/hanoi.txt
run: $(TARGET)
	./$(TARGET) $(FILE)

test: $(TARGET)
	./tests/run.sh

# the same tests as executable files
test-compiler: all
	./tests/run_compiler.sh

clean:
	rm -rf build

-include $(OBJS:.o=.d)

.PHONY: all run test test-compiler clean
