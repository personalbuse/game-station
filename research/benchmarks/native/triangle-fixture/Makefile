BUILD_DIR=build
include $(N64_INST)/include/n64.mk

all: native-triangles.z64
$(BUILD_DIR)/native-triangles.elf: $(BUILD_DIR)/native-triangles.o
native-triangles.z64: N64_ROM_TITLE="Game-Station RDP test"
