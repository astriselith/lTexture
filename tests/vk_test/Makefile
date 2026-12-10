SHELL := /bin/bash

# ============================================================
# Caminhos
# ============================================================

ROOT         := ../../..
MATH_DIR     := $(ROOT)/Math/build
GEOMETRY_DIR := $(ROOT)/Geometry/build
TEXTURE_DIR  := $(ROOT)/Texture/build

MATH_LIB     := $(MATH_DIR)/libmath.a
GEOMETRY_LIB := $(GEOMETRY_DIR)/libgeometry.a
TEXTURE_LIB  := $(TEXTURE_DIR)/libtexture.a

MATH_SRC     := $(ROOT)/Math/src
GEOMETRY_SRC := $(ROOT)/Geometry/src
TEXTURE_SRC  := $(ROOT)/Texture/src

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra \
            -I$(MATH_SRC) -I$(GEOMETRY_SRC) -I$(TEXTURE_SRC)

SLANGC       := slangc
SLANGC_FLAGS := -target spirv -fvk-use-entrypoint-name

BUILD  := build
TARGET := $(BUILD)/vk_test

# ============================================================
# Vulkan + GLFW
# ============================================================

VULKAN_CFLAGS := $(shell pkg-config --cflags vulkan 2>/dev/null)
VULKAN_LIBS   := $(shell pkg-config --libs vulkan 2>/dev/null)
GLFW_CFLAGS   := $(shell pkg-config --cflags glfw3 2>/dev/null)
GLFW_LIBS     := $(shell pkg-config --libs glfw3 2>/dev/null)

ifeq ($(VULKAN_LIBS),)
    VULKAN_LIBS := -lvulkan
endif
ifeq ($(GLFW_LIBS),)
    GLFW_LIBS := -lglfw
endif

# ============================================================
# Shaders Slang
# ============================================================

SHADER_SRC := shaders/shader.slang
SHADERS    := $(BUILD)/shaders/shader.vert.spv \
              $(BUILD)/shaders/shader.frag.spv

# ============================================================
# Regras
# ============================================================

.PHONY: all clean run check shaders math geometry texture

all: math geometry texture $(TARGET) $(SHADERS)

math:
	@echo "[vk_test] garantindo Math..."
	@$(MAKE) -C $(ROOT)/Math all

geometry: | math
	@echo "[vk_test] garantindo Geometry..."
	@$(MAKE) -C $(ROOT)/Geometry all

texture: | math
	@echo "[vk_test] garantindo Texture..."
	@$(MAKE) -C $(ROOT)/Texture all

$(TARGET): vk_test.cpp $(GEOMETRY_LIB) $(MATH_LIB) $(TEXTURE_LIB) | math geometry texture
	@mkdir -p $(@D)
	@echo "[vk_test] linkando $(notdir $@)"
	@$(CXX) $(CXXFLAGS) $(VULKAN_CFLAGS) $(GLFW_CFLAGS) \
	       vk_test.cpp \
	       $(GEOMETRY_LIB) $(TEXTURE_LIB) $(MATH_LIB) \
	       $(VULKAN_LIBS) $(GLFW_LIBS) -o $@

$(BUILD)/shaders/shader.vert.spv: $(SHADER_SRC)
	@mkdir -p $(@D)
	@echo "[shaders] compilando vertex ($<)"
	@$(SLANGC) $< $(SLANGC_FLAGS) -entry vertexMain -stage vertex -o $@
	@if command -v spirv-val >/dev/null 2>&1; then \
	    spirv-val --target-env vulkan1.2 $@ >/dev/null && echo "  [OK] $@"; \
	fi

$(BUILD)/shaders/shader.frag.spv: $(SHADER_SRC)
	@mkdir -p $(@D)
	@echo "[shaders] compilando fragment ($<)"
	@$(SLANGC) $< $(SLANGC_FLAGS) -entry fragmentMain -stage fragment -o $@
	@if command -v spirv-val >/dev/null 2>&1; then \
	    spirv-val --target-env vulkan1.2 $@ >/dev/null && echo "  [OK] $@"; \
	fi

shaders: $(SHADERS)

run: all
	@echo "[vk_test] executando"
	@cd $(BUILD) && ./vk_test

clean:
	@echo "[vk_test] limpando $(BUILD)"
	@rm -rf $(BUILD)

check:
	@echo "=== Vulkan ==="
	@pkg-config --exists vulkan && echo "  pkg-config: vulkan OK" || echo "  pkg-config: vulkan AUSENTE"
	@echo ""
	@echo "=== GLFW ==="
	@pkg-config --exists glfw3 && echo "  pkg-config: glfw3 OK" || echo "  pkg-config: glfw3 AUSENTE"
	@echo ""
	@echo "=== Slang ==="
	@if command -v slangc >/dev/null 2>&1; then \
	    echo "  slangc em: $$(command -v slangc)"; \
	else \
	    echo "  slangc NÃO encontrado"; \
	fi
	@echo ""
	@echo "=== spirv-val ==="
	@command -v spirv-val >/dev/null 2>&1 && echo "  spirv-val OK" || echo "  spirv-val AUSENTE"
	@echo ""
	@echo "=== Math ==="
	@if [ -f $(MATH_LIB) ]; then echo "  $(MATH_LIB) existe"; else echo "  $(MATH_LIB) ausente"; fi
	@echo ""
	@echo "=== Geometry ==="
	@if [ -f $(GEOMETRY_LIB) ]; then echo "  $(GEOMETRY_LIB) existe"; else echo "  $(GEOMETRY_LIB) ausente"; fi
	@echo ""
	@echo "=== Texture ==="
	@if [ -f $(TEXTURE_LIB) ]; then echo "  $(TEXTURE_LIB) existe"; else echo "  $(TEXTURE_LIB) ausente"; fi