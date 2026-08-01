CXX := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -pedantic -Iinclude

APP := ak_simulator
TEST_APP := ak_tests

APP_SOURCES := \
	src/main.cpp \
	src/VehicleModel.cpp \
	src/WheelRotation.cpp \
	src/WheelSensorSimulator.cpp \
	src/AkProtocol.cpp \
	src/TransmissionChannel.cpp \
	src/ConsoleUI.cpp \
	src/TerminalRenderer.cpp \
	src/TerminalInput.cpp \
	src/SimulationEngine.cpp

TEST_SOURCES := \
	tests/tests.cpp \
	src/VehicleModel.cpp \
	src/WheelRotation.cpp \
	src/WheelSensorSimulator.cpp \
	src/AkProtocol.cpp \
	src/TransmissionChannel.cpp

all: $(APP)

$(APP): $(APP_SOURCES)
	$(CXX) $(CXXFLAGS) $(APP_SOURCES) -o $(APP)

test: $(TEST_APP)
	./$(TEST_APP)

$(TEST_APP): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) -o $(TEST_APP)

clean:
	rm -f $(APP) $(TEST_APP)

re: clean all

.PHONY: all test clean re