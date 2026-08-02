CXX       := c++
CPPFLAGS  := -Iinclude
CXXFLAGS  := -std=c++17 -Wall -Wextra -Werror -pedantic
LDFLAGS   :=

NAME      := ak_simulator
TEST_NAME := ak_tests

SRC_DIR   := src
TEST_DIR  := tests
OBJ_DIR   := build/obj
TEST_OBJ_DIR := build/test_obj

APP_SOURCE_NAMES := \
	main.cpp \
	VehicleModel.cpp \
	WheelRotation.cpp \
	WheelSensorSimulator.cpp \
	AkProtocol.cpp \
	TransmissionChannel.cpp \
	ConsoleUI.cpp \
	TerminalRenderer.cpp \
	TerminalInput.cpp \
	SimulationEngine.cpp

COMMON_SOURCE_NAMES := \
	VehicleModel.cpp \
	WheelRotation.cpp \
	WheelSensorSimulator.cpp \
	AkProtocol.cpp \
	TransmissionChannel.cpp

TEST_SOURCE_NAMES := \
	tests.cpp

APP_SOURCES    := $(addprefix $(SRC_DIR)/,$(APP_SOURCE_NAMES))
COMMON_SOURCES := $(addprefix $(SRC_DIR)/,$(COMMON_SOURCE_NAMES))
TEST_SOURCES   := $(addprefix $(TEST_DIR)/,$(TEST_SOURCE_NAMES))

APP_OBJECTS := \
	$(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(APP_SOURCES))

TEST_COMMON_OBJECTS := \
	$(patsubst $(SRC_DIR)/%.cpp,$(TEST_OBJ_DIR)/src/%.o,$(COMMON_SOURCES))

TEST_OBJECTS := \
	$(patsubst $(TEST_DIR)/%.cpp,$(TEST_OBJ_DIR)/tests/%.o,$(TEST_SOURCES))

APP_DEPENDENCIES := $(APP_OBJECTS:.o=.d)

TEST_DEPENDENCIES := \
	$(TEST_COMMON_OBJECTS:.o=.d) \
	$(TEST_OBJECTS:.o=.d)

.PHONY: all test clean fclean re

all: $(NAME)

test: $(TEST_NAME)

	@./$(TEST_NAME)

$(NAME): $(APP_OBJECTS)
	@echo "LD   $@"
	@$(CXX) $(LDFLAGS) $(APP_OBJECTS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "CXX  $<"
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST_NAME): $(TEST_COMMON_OBJECTS) $(TEST_OBJECTS)
	@echo "LD   $@"
	@$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(TEST_OBJ_DIR)/src/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "CXX  $<"
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST_OBJ_DIR)/tests/%.o: $(TEST_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "CXX  $<"
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@
clean:
	@echo "CLEAN build"
	@rm -rf build

fclean: clean
	@echo "CLEAN binaries"
	@rm -f $(NAME) $(TEST_NAME)

re: fclean all

-include $(APP_DEPENDENCIES)
-include $(TEST_DEPENDENCIES)
