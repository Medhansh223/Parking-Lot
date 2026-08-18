CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra

SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = parking_lot_app

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
