################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CMSIS/core/core_cm3.c 

OBJS += \
./CMSIS/core/core_cm3.o 

C_DEPS += \
./CMSIS/core/core_cm3.d 


# Each subdirectory must supply rules for building sources it contributes
CMSIS/core/%.o CMSIS/core/%.su CMSIS/core/%.cyclo: ../CMSIS/core/%.c CMSIS/core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DSTM32F1 -DSTM32F103VETx -DSTM32 -c -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/inc" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/CMSIS/core" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/CMSIS/device" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/inc" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/StdPeriph_Driver/inc" -O3 -ffunction-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-CMSIS-2f-core

clean-CMSIS-2f-core:
	-$(RM) ./CMSIS/core/core_cm3.cyclo ./CMSIS/core/core_cm3.d ./CMSIS/core/core_cm3.o ./CMSIS/core/core_cm3.su

.PHONY: clean-CMSIS-2f-core

