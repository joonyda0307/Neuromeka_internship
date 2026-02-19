################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Dave/Generated/SEGGER_RTT/SEGGER_RTT.c \
../Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_GCC.c \
../Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_IAR.c \
../Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_KEIL.c \
../Dave/Generated/SEGGER_RTT/SEGGER_RTT_printf.c 

S_UPPER_SRCS += \
../Dave/Generated/SEGGER_RTT/SEGGER_RTT_ASM_ARMv7M.S 

OBJS += \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT.o \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_ASM_ARMv7M.o \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_GCC.o \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_IAR.o \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_KEIL.o \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_printf.o 

S_UPPER_DEPS += \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_ASM_ARMv7M.d 

C_DEPS += \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT.d \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_GCC.d \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_IAR.d \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_Syscalls_KEIL.d \
./Dave/Generated/SEGGER_RTT/SEGGER_RTT_printf.d 


# Each subdirectory must supply rules for building sources it contributes
Dave/Generated/SEGGER_RTT/%.o: ../Dave/Generated/SEGGER_RTT/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: ARM-GCC C Compiler'
	"$(TOOLCHAIN_ROOT)/bin/arm-none-eabi-gcc" -MMD -MT "$@" -DXMC4800_E196x2048 -D_BOARD_Rev_C -I"$(PROJECT_LOC)/Libraries/XMCLib/inc" -I"$(PROJECT_LOC)/SSC/Src" -I"$(PROJECT_LOC)/Libraries/CMSIS/Include" -I"$(PROJECT_LOC)/Libraries/CMSIS/Infineon/XMC4800_series/Include" -I"$(PROJECT_LOC)" -I"$(PROJECT_LOC)/Dave/Generated" -I"$(PROJECT_LOC)/Libraries" -I"$(PROJECT_LOC)/Dave/Generated/CAN_NODE" -I"$(PROJECT_LOC)/Dave/Generated/SEGGER_RTT" -I"$(PROJECT_LOC)/Dave/Generated/INTERRUPT" -O0 -ffunction-sections -fdata-sections -Wall -std=gnu99 -mfloat-abi=softfp -Wa,-adhlns="$@.lst" -pipe -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d) $@" -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -g -gdwarf-2 -o "$@" "$<" 
	@echo 'Finished building: $<'
	@echo.
Dave/Generated/SEGGER_RTT/%.o: ../Dave/Generated/SEGGER_RTT/%.S
	@echo 'Building file: $<'
	@echo 'Invoking: ARM-GCC Assembler'
	"$(TOOLCHAIN_ROOT)/bin/arm-none-eabi-gcc" -MMD -MT "$@" -x assembler-with-cpp -DXMC4800_E196x2048 -D_BOARD_Rev_C -I"$(PROJECT_LOC)/Libraries/XMCLib/inc" -I"$(PROJECT_LOC)" -I"$(PROJECT_LOC)/Dave/Generated" -Wall -Wa,-adhlns="$@.lst" -mfloat-abi=softfp -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d) $@" -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mthumb -g -gdwarf-2 -o "$@" "$<" 
	@echo 'Finished building: $<'
	@echo.

