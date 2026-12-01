/*
* Copyright 2026 Chair of EDA, Technical University of Munich
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*	 http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/********************* AUTO GENERATE FILE (create by M2-ISA-R-Perf) *********************/


#ifndef SWEVAL_BACKENDS_ARA_ZVL2048B_PERFORMANCE_MODEL_H
#define SWEVAL_BACKENDS_ARA_ZVL2048B_PERFORMANCE_MODEL_H

#include <stdbool.h>
#include <string>
#include <cstdint>

#include "PerformanceModel.h"
#include "Channel.h"

#include "models/common/StandardRegisterModel.h"
#include "models/cva6/BranchPredictionModel.h"
#include "models/cva6/ClobberModel.h"
#include "models/cva6/ICacheModel.h"
#include "models/Ara/AraModel.h"
#include "models/cva6/DividerModel.h"
#include "models/cva6/DividerUnsignedModel.h"
#include "models/cva6/DCacheModel.h"
#include "models/Ara/AraAnswerDelay.h"
#include "models/Ara/AraExecDelay.h"

namespace Ara_zvl2048b{

extern SchedulingFunctionSet* Ara_zvl2048b_SchedulingFunctionSet;

class Ara_zvl2048b_PerformanceModel : public PerformanceModel
{
public:

  Ara_zvl2048b_PerformanceModel() : PerformanceModel("Ara_zvl2048b", Ara_zvl2048b_SchedulingFunctionSet)
    ,IF_stage(3,0)
    ,IQ_stage(7,0)
    ,EX_stage(8,0)
    ,A_DISP_stg(8,0)
    ,COM_stage(2,0)
    ,A_SEQ_stg(8,0)
    ,A_VALU_stg(4,0)
    ,A_VMFPU_stg(4,0)
    ,A_VLDU_stg(4,0)
    ,A_VSTU_stg(4,0)
    ,A_SLDU_stg(2,0)
    ,A_DONE_stg(8,0)
    ,regModel(this)
    ,dynBranchPredModel(this)
    ,clobberModel(this)
    ,iCacheModel(this)
    ,araModel(this)
    ,divider(this)
    ,divider_u(this)
    ,dCacheModel(this)
    ,araAnswerDelay(this)
    ,araExecDelay(this)
  {};

  // Single-Element Timing Variables
  uint64_t PC_stage = 0;
  uint64_t IF_substage_0 = 0;
  uint64_t IF_substage_1 = 0;
  uint64_t IF_substage_2 = 0;
  uint64_t ID_stage = 0;
  uint64_t IS_stage = 0;
  uint64_t EX_substage_alu = 0;
  uint64_t EX_substage_mul_i = 0;
  uint64_t EX_substage_mul_o = 0;
  uint64_t EX_substage_div = 0;
  uint64_t EX_substage_lCtrl = 0;
  uint64_t EX_substage_dCache = 0;
  uint64_t EX_substage_lUnit = 0;
  uint64_t EX_substage_sCtrl = 0;
  uint64_t EX_substage_sUnit = 0;
  uint64_t A_MASKU_stg = 0;

  // Multi-Element Timing Variables
  MultiElementTimingVariable IF_stage;
  MultiElementTimingVariable IQ_stage;
  MultiElementTimingVariable EX_stage;
  MultiElementTimingVariable A_DISP_stg;
  MultiElementTimingVariable COM_stage;
  MultiElementTimingVariable A_SEQ_stg;
  MultiElementTimingVariable A_VALU_stg;
  MultiElementTimingVariable A_VMFPU_stg;
  MultiElementTimingVariable A_VLDU_stg;
  MultiElementTimingVariable A_VSTU_stg;
  MultiElementTimingVariable A_SLDU_stg;
  MultiElementTimingVariable A_DONE_stg;

  // External Resource Models
  common::StandardRegisterModel regModel;
  cva6::BranchPredictionModel dynBranchPredModel;
  cva6::ClobberModel clobberModel;
  cva6::ICacheModel iCacheModel;
  Ara::AraModel araModel;
  cva6::DividerModel divider;
  cva6::DividerUnsignedModel divider_u;
  cva6::DCacheModel dCacheModel;
  Ara::AraAnswerDelay araAnswerDelay;
  Ara::AraExecDelay araExecDelay;

  virtual void connectChannel(Channel*);
  virtual uint64_t getCycleCount(void);
  virtual std::string getPipelineStream(void);
  virtual std::string getPrintHeader(void);

};

} // namespace Ara_zvl2048b

#endif // SWEVAL_BACKENDS_ARA_ZVL2048B_PERFORMANCE_MODEL_H