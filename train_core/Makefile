CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -O2

TARGET = train_supervision_engine
SRCS = main.cpp Train.cpp TcpServer.cpp NetworkManager.cpp Logger.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS) engine.log
