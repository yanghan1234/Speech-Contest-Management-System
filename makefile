# 编译器设置
CXX = g++
CXXFLAGS = -std=c++11 -Wall -I.

# 目标可执行文件
TARGET = speechCompetition

# 源文件和头文件
SRCS = speechCompetition.cpp speechManager.cpp
HDRS = speechManager.h
OBJS = $(SRCS:.cpp=.o)

# 默认目标
all: $(TARGET)

# 生成可执行文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译.cpp文件为.o文件
%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理生成的文件
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean