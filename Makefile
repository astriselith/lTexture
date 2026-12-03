SHELL    := /bin/bash
CXX      := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Isrc -I../Math/src
AR       := ar
ARFLAGS  := rcs

SRC_DIR  := src
BUILD    := build
LIB      := $(BUILD)/libtexture.a
TEST     := $(BUILD)/test

MATH_DIR := ../Math/build
MATH_LIB := $(MATH_DIR)/libmath.a

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean test run math

all: math $(LIB)

math:
	@echo "[Texture] garantindo Math..."
	@$(MAKE) -C ../Math all

$(LIB): $(OBJS)
	@mkdir -p $(@D)
	@echo "[Texture] arquivando $(notdir $@) ($(words $(OBJS)) objetos)"
	@$(AR) $(ARFLAGS) $@ $^

$(BUILD)/%.o: $(SRC_DIR)/%.cpp | math
	@mkdir -p $(@D)
	@echo "[Texture] compilando $<"
	@$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST): main.cpp $(LIB) | math
	@mkdir -p $(@D)
	@echo "[Texture] linkando $(notdir $@)"
	@$(CXX) $(CXXFLAGS) main.cpp \
	       -L$(BUILD) -ltexture \
	       -L$(MATH_DIR) -lmath \
	       -o $@

test: $(TEST)
	@echo "[Texture] rodando testes"
	@./$(TEST)

run: test

clean:
	@echo "[Texture] limpando $(BUILD)"
	@rm -rf $(BUILD)

-include $(DEPS)