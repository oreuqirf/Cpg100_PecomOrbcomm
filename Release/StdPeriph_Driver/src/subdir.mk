################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../StdPeriph_Driver/src/misc.c \
../StdPeriph_Driver/src/stm32f10x_adc.c \
../StdPeriph_Driver/src/stm32f10x_bkp.c \
../StdPeriph_Driver/src/stm32f10x_can.c \
../StdPeriph_Driver/src/stm32f10x_cec.c \
../StdPeriph_Driver/src/stm32f10x_crc.c \
../StdPeriph_Driver/src/stm32f10x_dac.c \
../StdPeriph_Driver/src/stm32f10x_dbgmcu.c \
../StdPeriph_Driver/src/stm32f10x_dma.c \
../StdPeriph_Driver/src/stm32f10x_exti.c \
../StdPeriph_Driver/src/stm32f10x_flash.c \
../StdPeriph_Driver/src/stm32f10x_fsmc.c \
../StdPeriph_Driver/src/stm32f10x_gpio.c \
../StdPeriph_Driver/src/stm32f10x_i2c.c \
../StdPeriph_Driver/src/stm32f10x_iwdg.c \
../StdPeriph_Driver/src/stm32f10x_pwr.c \
../StdPeriph_Driver/src/stm32f10x_rcc.c \
../StdPeriph_Driver/src/stm32f10x_rtc.c \
../StdPeriph_Driver/src/stm32f10x_sdio.c \
../StdPeriph_Driver/src/stm32f10x_spi.c \
../StdPeriph_Driver/src/stm32f10x_tim.c \
../StdPeriph_Driver/src/stm32f10x_usart.c \
../StdPeriph_Driver/src/stm32f10x_wwdg.c 

OBJS += \
./StdPeriph_Driver/src/misc.o \
./StdPeriph_Driver/src/stm32f10x_adc.o \
./StdPeriph_Driver/src/stm32f10x_bkp.o \
./StdPeriph_Driver/src/stm32f10x_can.o \
./StdPeriph_Driver/src/stm32f10x_cec.o \
./StdPeriph_Driver/src/stm32f10x_crc.o \
./StdPeriph_Driver/src/stm32f10x_dac.o \
./StdPeriph_Driver/src/stm32f10x_dbgmcu.o \
./StdPeriph_Driver/src/stm32f10x_dma.o \
./StdPeriph_Driver/src/stm32f10x_exti.o \
./StdPeriph_Driver/src/stm32f10x_flash.o \
./StdPeriph_Driver/src/stm32f10x_fsmc.o \
./StdPeriph_Driver/src/stm32f10x_gpio.o \
./StdPeriph_Driver/src/stm32f10x_i2c.o \
./StdPeriph_Driver/src/stm32f10x_iwdg.o \
./StdPeriph_Driver/src/stm32f10x_pwr.o \
./StdPeriph_Driver/src/stm32f10x_rcc.o \
./StdPeriph_Driver/src/stm32f10x_rtc.o \
./StdPeriph_Driver/src/stm32f10x_sdio.o \
./StdPeriph_Driver/src/stm32f10x_spi.o \
./StdPeriph_Driver/src/stm32f10x_tim.o \
./StdPeriph_Driver/src/stm32f10x_usart.o \
./StdPeriph_Driver/src/stm32f10x_wwdg.o 

C_DEPS += \
./StdPeriph_Driver/src/misc.d \
./StdPeriph_Driver/src/stm32f10x_adc.d \
./StdPeriph_Driver/src/stm32f10x_bkp.d \
./StdPeriph_Driver/src/stm32f10x_can.d \
./StdPeriph_Driver/src/stm32f10x_cec.d \
./StdPeriph_Driver/src/stm32f10x_crc.d \
./StdPeriph_Driver/src/stm32f10x_dac.d \
./StdPeriph_Driver/src/stm32f10x_dbgmcu.d \
./StdPeriph_Driver/src/stm32f10x_dma.d \
./StdPeriph_Driver/src/stm32f10x_exti.d \
./StdPeriph_Driver/src/stm32f10x_flash.d \
./StdPeriph_Driver/src/stm32f10x_fsmc.d \
./StdPeriph_Driver/src/stm32f10x_gpio.d \
./StdPeriph_Driver/src/stm32f10x_i2c.d \
./StdPeriph_Driver/src/stm32f10x_iwdg.d \
./StdPeriph_Driver/src/stm32f10x_pwr.d \
./StdPeriph_Driver/src/stm32f10x_rcc.d \
./StdPeriph_Driver/src/stm32f10x_rtc.d \
./StdPeriph_Driver/src/stm32f10x_sdio.d \
./StdPeriph_Driver/src/stm32f10x_spi.d \
./StdPeriph_Driver/src/stm32f10x_tim.d \
./StdPeriph_Driver/src/stm32f10x_usart.d \
./StdPeriph_Driver/src/stm32f10x_wwdg.d 


# Each subdirectory must supply rules for building sources it contributes
StdPeriph_Driver/src/%.o StdPeriph_Driver/src/%.su StdPeriph_Driver/src/%.cyclo: ../StdPeriph_Driver/src/%.c StdPeriph_Driver/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DSTM32F1 -DSTM32F103VETx -DSTM32 -c -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/inc" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/CMSIS/core" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/CMSIS/device" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/inc" -I"/home/friq/STM32CubeIDE/workspace_1.19.0/Cpg100_4044X_PecomOrbcomm/StdPeriph_Driver/inc" -O3 -ffunction-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-StdPeriph_Driver-2f-src

clean-StdPeriph_Driver-2f-src:
	-$(RM) ./StdPeriph_Driver/src/misc.cyclo ./StdPeriph_Driver/src/misc.d ./StdPeriph_Driver/src/misc.o ./StdPeriph_Driver/src/misc.su ./StdPeriph_Driver/src/stm32f10x_adc.cyclo ./StdPeriph_Driver/src/stm32f10x_adc.d ./StdPeriph_Driver/src/stm32f10x_adc.o ./StdPeriph_Driver/src/stm32f10x_adc.su ./StdPeriph_Driver/src/stm32f10x_bkp.cyclo ./StdPeriph_Driver/src/stm32f10x_bkp.d ./StdPeriph_Driver/src/stm32f10x_bkp.o ./StdPeriph_Driver/src/stm32f10x_bkp.su ./StdPeriph_Driver/src/stm32f10x_can.cyclo ./StdPeriph_Driver/src/stm32f10x_can.d ./StdPeriph_Driver/src/stm32f10x_can.o ./StdPeriph_Driver/src/stm32f10x_can.su ./StdPeriph_Driver/src/stm32f10x_cec.cyclo ./StdPeriph_Driver/src/stm32f10x_cec.d ./StdPeriph_Driver/src/stm32f10x_cec.o ./StdPeriph_Driver/src/stm32f10x_cec.su ./StdPeriph_Driver/src/stm32f10x_crc.cyclo ./StdPeriph_Driver/src/stm32f10x_crc.d ./StdPeriph_Driver/src/stm32f10x_crc.o ./StdPeriph_Driver/src/stm32f10x_crc.su ./StdPeriph_Driver/src/stm32f10x_dac.cyclo ./StdPeriph_Driver/src/stm32f10x_dac.d ./StdPeriph_Driver/src/stm32f10x_dac.o ./StdPeriph_Driver/src/stm32f10x_dac.su ./StdPeriph_Driver/src/stm32f10x_dbgmcu.cyclo ./StdPeriph_Driver/src/stm32f10x_dbgmcu.d ./StdPeriph_Driver/src/stm32f10x_dbgmcu.o ./StdPeriph_Driver/src/stm32f10x_dbgmcu.su ./StdPeriph_Driver/src/stm32f10x_dma.cyclo ./StdPeriph_Driver/src/stm32f10x_dma.d ./StdPeriph_Driver/src/stm32f10x_dma.o ./StdPeriph_Driver/src/stm32f10x_dma.su ./StdPeriph_Driver/src/stm32f10x_exti.cyclo ./StdPeriph_Driver/src/stm32f10x_exti.d ./StdPeriph_Driver/src/stm32f10x_exti.o ./StdPeriph_Driver/src/stm32f10x_exti.su ./StdPeriph_Driver/src/stm32f10x_flash.cyclo ./StdPeriph_Driver/src/stm32f10x_flash.d ./StdPeriph_Driver/src/stm32f10x_flash.o ./StdPeriph_Driver/src/stm32f10x_flash.su ./StdPeriph_Driver/src/stm32f10x_fsmc.cyclo ./StdPeriph_Driver/src/stm32f10x_fsmc.d ./StdPeriph_Driver/src/stm32f10x_fsmc.o ./StdPeriph_Driver/src/stm32f10x_fsmc.su ./StdPeriph_Driver/src/stm32f10x_gpio.cyclo ./StdPeriph_Driver/src/stm32f10x_gpio.d ./StdPeriph_Driver/src/stm32f10x_gpio.o ./StdPeriph_Driver/src/stm32f10x_gpio.su ./StdPeriph_Driver/src/stm32f10x_i2c.cyclo ./StdPeriph_Driver/src/stm32f10x_i2c.d ./StdPeriph_Driver/src/stm32f10x_i2c.o ./StdPeriph_Driver/src/stm32f10x_i2c.su ./StdPeriph_Driver/src/stm32f10x_iwdg.cyclo ./StdPeriph_Driver/src/stm32f10x_iwdg.d ./StdPeriph_Driver/src/stm32f10x_iwdg.o ./StdPeriph_Driver/src/stm32f10x_iwdg.su ./StdPeriph_Driver/src/stm32f10x_pwr.cyclo ./StdPeriph_Driver/src/stm32f10x_pwr.d ./StdPeriph_Driver/src/stm32f10x_pwr.o ./StdPeriph_Driver/src/stm32f10x_pwr.su ./StdPeriph_Driver/src/stm32f10x_rcc.cyclo ./StdPeriph_Driver/src/stm32f10x_rcc.d ./StdPeriph_Driver/src/stm32f10x_rcc.o ./StdPeriph_Driver/src/stm32f10x_rcc.su ./StdPeriph_Driver/src/stm32f10x_rtc.cyclo ./StdPeriph_Driver/src/stm32f10x_rtc.d ./StdPeriph_Driver/src/stm32f10x_rtc.o ./StdPeriph_Driver/src/stm32f10x_rtc.su ./StdPeriph_Driver/src/stm32f10x_sdio.cyclo ./StdPeriph_Driver/src/stm32f10x_sdio.d ./StdPeriph_Driver/src/stm32f10x_sdio.o ./StdPeriph_Driver/src/stm32f10x_sdio.su ./StdPeriph_Driver/src/stm32f10x_spi.cyclo ./StdPeriph_Driver/src/stm32f10x_spi.d ./StdPeriph_Driver/src/stm32f10x_spi.o ./StdPeriph_Driver/src/stm32f10x_spi.su ./StdPeriph_Driver/src/stm32f10x_tim.cyclo ./StdPeriph_Driver/src/stm32f10x_tim.d ./StdPeriph_Driver/src/stm32f10x_tim.o ./StdPeriph_Driver/src/stm32f10x_tim.su ./StdPeriph_Driver/src/stm32f10x_usart.cyclo ./StdPeriph_Driver/src/stm32f10x_usart.d ./StdPeriph_Driver/src/stm32f10x_usart.o ./StdPeriph_Driver/src/stm32f10x_usart.su ./StdPeriph_Driver/src/stm32f10x_wwdg.cyclo ./StdPeriph_Driver/src/stm32f10x_wwdg.d ./StdPeriph_Driver/src/stm32f10x_wwdg.o ./StdPeriph_Driver/src/stm32f10x_wwdg.su

.PHONY: clean-StdPeriph_Driver-2f-src

