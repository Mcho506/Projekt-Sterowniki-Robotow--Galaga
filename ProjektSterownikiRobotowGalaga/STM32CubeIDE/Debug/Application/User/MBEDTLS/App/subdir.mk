################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/Repos/ProjektSterownikiRobotowGalaga/MBEDTLS/App/mbedtls.c 

OBJS += \
./Application/User/MBEDTLS/App/mbedtls.o 

C_DEPS += \
./Application/User/MBEDTLS/App/mbedtls.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/MBEDTLS/App/mbedtls.o: D:/Repos/ProjektSterownikiRobotowGalaga/MBEDTLS/App/mbedtls.c Application/User/MBEDTLS/App/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG '-DMBEDTLS_CONFIG_FILE=<mbedtls_config.h>' -DUSE_HAL_DRIVER -DSTM32F429xx -c -I../../Core/Inc -I../../MBEDTLS/App -I../../Drivers/STM32F4xx_HAL_Driver/Inc -I../../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../../Middlewares/Third_Party/mbedTLS/include/mbedtls -I../../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../../Middlewares/Third_Party/mbedTLS/include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-MBEDTLS-2f-App

clean-Application-2f-User-2f-MBEDTLS-2f-App:
	-$(RM) ./Application/User/MBEDTLS/App/mbedtls.cyclo ./Application/User/MBEDTLS/App/mbedtls.d ./Application/User/MBEDTLS/App/mbedtls.o ./Application/User/MBEDTLS/App/mbedtls.su

.PHONY: clean-Application-2f-User-2f-MBEDTLS-2f-App

