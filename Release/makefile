################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/subdir.mk
-include StdPeriph_Driver/src/subdir.mk
-include CMSIS/core/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := Cpg100_4044X_PecomOrbcomm
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
Cpg100_4044X_PecomOrbcomm.elf \

MAP_FILES += \
Cpg100_4044X_PecomOrbcomm.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
Cpg100_4044X_PecomOrbcomm.list \

OBJCOPY_HEX += \
Cpg100_4044X_PecomOrbcomm.hex \

OBJCOPY_BIN += \
Cpg100_4044X_PecomOrbcomm.bin \


# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: Cpg100_4044X_PecomOrbcomm.elf secondary-outputs

# Tool invocations
Cpg100_4044X_PecomOrbcomm.elf Cpg100_4044X_PecomOrbcomm.map: $(OBJS) $(USER_OBJS) /home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/LinkerScript.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "Cpg100_4044X_PecomOrbcomm.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m3 -T"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/LinkerScript.ld" --specs=nosys.specs -Wl,-Map="Cpg100_4044X_PecomOrbcomm.map" -Wl,--gc-sections -static -Wl,--wrap,printf -Wl,--wrap,vprintf -Wl,--wrap,fprintf -Wl,--wrap,vfprintf --specs=nano.specs -mfloat-abi=soft -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

Cpg100_4044X_PecomOrbcomm.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "Cpg100_4044X_PecomOrbcomm.list"
	@echo 'Finished building: $@'
	@echo ' '

Cpg100_4044X_PecomOrbcomm.hex: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O ihex $(EXECUTABLES) "Cpg100_4044X_PecomOrbcomm.hex"
	@echo 'Finished building: $@'
	@echo ' '

Cpg100_4044X_PecomOrbcomm.bin: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O binary $(EXECUTABLES) "Cpg100_4044X_PecomOrbcomm.bin"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) Cpg100_4044X_PecomOrbcomm.bin Cpg100_4044X_PecomOrbcomm.elf Cpg100_4044X_PecomOrbcomm.hex Cpg100_4044X_PecomOrbcomm.list Cpg100_4044X_PecomOrbcomm.map default.size.stdout
	-@echo ' '

post-build:
	arm-none-eabi-objcopy -O binary "Cpg100_4044X_PecomOrbcomm.elf" "Cpg100_4044X_PecomOrbcomm.bin"
	arm-none-eabi-objcopy -O ihex "Cpg100_4044X_PecomOrbcomm.elf" "Cpg100_4044X_PecomOrbcomm.hex"
	arm-none-eabi-size -B "Cpg100_4044X_PecomOrbcomm.elf"
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST) $(OBJCOPY_HEX) $(OBJCOPY_BIN)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified post-build

-include ../makefile.targets
