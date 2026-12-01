
TARGET_SOURCES(SWEVAL_BACKENDS_LIB PRIVATE
  	src/AssemblyTrace_RV64V_Channel.cpp
	src/AssemblyTrace_RV64V_Printer.cpp
	src/AssemblyTrace_RV64V_InstructionPrinters.cpp

)

TARGET_INCLUDE_DIRECTORIES(SWEVAL_BACKENDS_LIB PRIVATE
include
)
