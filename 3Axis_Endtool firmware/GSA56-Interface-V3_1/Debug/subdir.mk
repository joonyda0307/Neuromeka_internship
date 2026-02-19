################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../dmcan.c \
../firmwareupdate_SSC.c \
../flashprog.c \
../gsa56_state_machine.c \
../hw_config.c \
../m95m02_eeprom.c \
../main.c \
../simplestring.c 

OBJS += \
./dmcan.o \
./firmwareupdate_SSC.o \
./flashprog.o \
./gsa56_state_machine.o \
./hw_config.o \
./m95m02_eeprom.o \
./main.o \
./simplestring.o 

C_DEPS += \
./dmcan.d \
./firmwareupdate_SSC.d \
./flashprog.d \
./gsa56_state_machine.d \
./hw_config.d \
./m95m02_eeprom.d \
./main.d \
./simplestring.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c
	@echo 'Building file: $<'
	@echo 'Invoking: ARM-GCC C Compiler'
	"$(TOOLCHAIN_ROOT)/bin/arm-none-eabi-gcc" -MMD -MT "$@" -DXMC4800_E196x2048 -D_BOARD_Rev_C -I"$(PROJECT_LOC)/Libraries/XMCLib/inc" -I"$(PROJECT_LOC)/SSC/Src" -I"$(PROJECT_LOC)/Libraries/CMSIS/Include" -I"$(PROJECT_LOC)/Libraries/CMSIS/Infineon/XMC4800_series/Include" -I"$(PROJECT_LOC)" -I"$(PROJECT_LOC)/Dave/Generated" -I"$(PROJECT_LOC)/Libraries" -I"$(PROJECT_LOC)/Dave/Generated/CAN_NODE" -I"$(PROJECT_LOC)/Dave/Generated/SEGGER_RTT" -I"$(PROJECT_LOC)/Dave/Generated/INTERRUPT" -O0 -ffunction-sections -fdata-sections -Wall -std=gnu99 -mfloat-abi=softfp -Wa,-adhlns="$@.lst" -pipe -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d) $@" -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -g -gdwarf-2 -o "$@" "$<" 
	@echo 'Finished building: $<'
	@echo.

