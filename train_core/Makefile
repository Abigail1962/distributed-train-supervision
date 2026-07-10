CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread

TARGET = train_supervision_engine
SRCS = main.cpp Train.cpp TcpServer.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
