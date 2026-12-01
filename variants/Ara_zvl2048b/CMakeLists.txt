
TARGET_SOURCES(SWEVAL_BACKENDS_LIB PRIVATE
  	src/Ara_zvl2048b_InstructionPrinters.cpp
	src/Ara_zvl2048b_PerformanceModel.cpp
	src/Ara_zvl2048b_Printer.cpp
	src/Ara_zvl2048b_Channel.cpp
	src/Ara_zvl2048b_SchedulingFunction.cpp

)

TARGET_INCLUDE_DIRECTORIES(SWEVAL_BACKENDS_LIB PRIVATE
include
)
