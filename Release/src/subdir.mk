################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Stm32f10x_it.c \
../src/analog.c \
../src/ao.c \
../src/base64.c \
../src/calendar.c \
../src/configuration.c \
../src/consola.c \
../src/control.c \
../src/dosage.c \
../src/gps.c \
../src/hispeed.c \
../src/hw_adc.c \
../src/hw_dac.c \
../src/hw_digital.c \
../src/hw_extint.c \
../src/hw_io.c \
../src/hw_lpmode.c \
../src/hw_rtc.c \
../src/hw_spi_flash.c \
../src/hw_tim.c \
../src/hw_usart.c \
../src/i2c_ee.c \
../src/level.c \
../src/main.c \
../src/mmc.c \
../src/non_volatil.c \
../src/page.c \
../src/printf.c \
../src/sat_io.c \
../src/sat_mssg.c \
../src/satellite.c \
../src/startup_stm32f10x_hd.c \
../src/syscalls.c \
../src/system_stm32f10x.c 

OBJS += \
./src/Stm32f10x_it.o \
./src/analog.o \
./src/ao.o \
./src/base64.o \
./src/calendar.o \
./src/configuration.o \
./src/consola.o \
./src/control.o \
./src/dosage.o \
./src/gps.o \
./src/hispeed.o \
./src/hw_adc.o \
./src/hw_dac.o \
./src/hw_digital.o \
./src/hw_extint.o \
./src/hw_io.o \
./src/hw_lpmode.o \
./src/hw_rtc.o \
./src/hw_spi_flash.o \
./src/hw_tim.o \
./src/hw_usart.o \
./src/i2c_ee.o \
./src/level.o \
./src/main.o \
./src/mmc.o \
./src/non_volatil.o \
./src/page.o \
./src/printf.o \
./src/sat_io.o \
./src/sat_mssg.o \
./src/satellite.o \
./src/startup_stm32f10x_hd.o \
./src/syscalls.o \
./src/system_stm32f10x.o 

C_DEPS += \
./src/Stm32f10x_it.d \
./src/analog.d \
./src/ao.d \
./src/base64.d \
./src/calendar.d \
./src/configuration.d \
./src/consola.d \
./src/control.d \
./src/dosage.d \
./src/gps.d \
./src/hispeed.d \
./src/hw_adc.d \
./src/hw_dac.d \
./src/hw_digital.d \
./src/hw_extint.d \
./src/hw_io.d \
./src/hw_lpmode.d \
./src/hw_rtc.d \
./src/hw_spi_flash.d \
./src/hw_tim.d \
./src/hw_usart.d \
./src/i2c_ee.d \
./src/level.d \
./src/main.d \
./src/mmc.d \
./src/non_volatil.d \
./src/page.d \
./src/printf.d \
./src/sat_io.d \
./src/sat_mssg.d \
./src/satellite.d \
./src/startup_stm32f10x_hd.d \
./src/syscalls.d \
./src/system_stm32f10x.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o src/%.su src/%.cyclo: ../src/%.c src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DSTM32F1 -DSTM32F103VETx -DSTM32 -c -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/inc" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/CMSIS/core" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/CMSIS/device" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/inc" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/StdPeriph_Driver/inc" -O3 -ffunction-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-src

clean-src:
	-$(RM) ./src/Stm32f10x_it.cyclo ./src/Stm32f10x_it.d ./src/Stm32f10x_it.o ./src/Stm32f10x_it.su ./src/analog.cyclo ./src/analog.d ./src/analog.o ./src/analog.su ./src/ao.cyclo ./src/ao.d ./src/ao.o ./src/ao.su ./src/base64.cyclo ./src/base64.d ./src/base64.o ./src/base64.su ./src/calendar.cyclo ./src/calendar.d ./src/calendar.o ./src/calendar.su ./src/configuration.cyclo ./src/configuration.d ./src/configuration.o ./src/configuration.su ./src/consola.cyclo ./src/consola.d ./src/consola.o ./src/consola.su ./src/control.cyclo ./src/control.d ./src/control.o ./src/control.su ./src/dosage.cyclo ./src/dosage.d ./src/dosage.o ./src/dosage.su ./src/gps.cyclo ./src/gps.d ./src/gps.o ./src/gps.su ./src/hispeed.cyclo ./src/hispeed.d ./src/hispeed.o ./src/hispeed.su ./src/hw_adc.cyclo ./src/hw_adc.d ./src/hw_adc.o ./src/hw_adc.su ./src/hw_dac.cyclo ./src/hw_dac.d ./src/hw_dac.o ./src/hw_dac.su ./src/hw_digital.cyclo ./src/hw_digital.d ./src/hw_digital.o ./src/hw_digital.su ./src/hw_extint.cyclo ./src/hw_extint.d ./src/hw_extint.o ./src/hw_extint.su ./src/hw_io.cyclo ./src/hw_io.d ./src/hw_io.o ./src/hw_io.su ./src/hw_lpmode.cyclo ./src/hw_lpmode.d ./src/hw_lpmode.o ./src/hw_lpmode.su ./src/hw_rtc.cyclo ./src/hw_rtc.d ./src/hw_rtc.o ./src/hw_rtc.su ./src/hw_spi_flash.cyclo ./src/hw_spi_flash.d ./src/hw_spi_flash.o ./src/hw_spi_flash.su ./src/hw_tim.cyclo ./src/hw_tim.d ./src/hw_tim.o ./src/hw_tim.su ./src/hw_usart.cyclo ./src/hw_usart.d ./src/hw_usart.o ./src/hw_usart.su ./src/i2c_ee.cyclo ./src/i2c_ee.d ./src/i2c_ee.o ./src/i2c_ee.su ./src/level.cyclo ./src/level.d ./src/level.o ./src/level.su ./src/main.cyclo ./src/main.d ./src/main.o ./src/main.su ./src/mmc.cyclo ./src/mmc.d ./src/mmc.o ./src/mmc.su ./src/non_volatil.cyclo ./src/non_volatil.d ./src/non_volatil.o ./src/non_volatil.su ./src/page.cyclo ./src/page.d ./src/page.o ./src/page.su ./src/printf.cyclo ./src/printf.d ./src/printf.o ./src/printf.su ./src/sat_io.cyclo ./src/sat_io.d ./src/sat_io.o ./src/sat_io.su ./src/sat_mssg.cyclo ./src/sat_mssg.d ./src/sat_mssg.o ./src/sat_mssg.su ./src/satellite.cyclo ./src/satellite.d ./src/satellite.o ./src/satellite.su ./src/startup_stm32f10x_hd.cyclo ./src/startup_stm32f10x_hd.d ./src/startup_stm32f10x_hd.o ./src/startup_stm32f10x_hd.su ./src/syscalls.cyclo ./src/syscalls.d ./src/syscalls.o ./src/syscalls.su ./src/system_stm32f10x.cyclo ./src/system_stm32f10x.d ./src/system_stm32f10x.o ./src/system_stm32f10x.su

.PHONY: clean-src

