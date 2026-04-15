CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

SRCS = main.cpp Person.cpp User.cpp Staff.cpp Broker.cpp \
       Company.cpp Stock.cpp Portfolio.cpp \
       TradeOrder.cpp Transaction.cpp Complaint.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = trading_system

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
