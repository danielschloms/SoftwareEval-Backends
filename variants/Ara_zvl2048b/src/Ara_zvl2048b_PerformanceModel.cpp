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


#include "Ara_zvl2048b_PerformanceModel.h"

#include <stdbool.h>
#include <string>
#include <sstream>
#include <algorithm>

#include "Channel.h"

#include "Ara_zvl2048b_Channel.h"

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

void Ara_zvl2048b_PerformanceModel::connectChannel(Channel* channel_)
{
  Ara_zvl2048b_Channel* channel = static_cast<Ara_zvl2048b_Channel*>(channel_);

  regModel.rs1_ptr = channel->rs1;
  regModel.rs2_ptr = channel->rs2;
  regModel.rd_ptr = channel->rd;

  dynBranchPredModel.pc_ptr = channel->pc;
  dynBranchPredModel.brTarget_ptr = channel->brTarget;
  dynBranchPredModel.rs1_ptr = channel->rs1;
  dynBranchPredModel.rd_ptr = channel->rd;
  dynBranchPredModel.imm_ptr = channel->imm;

  clobberModel.rd_ptr = channel->rd;

  iCacheModel.pc_ptr = channel->pc;

  araModel.vs1_ptr = channel->vs1;
  araModel.vs2_ptr = channel->vs2;
  araModel.vs3_ptr = channel->vs3;
  araModel.vd_ptr = channel->vd;
  araModel.vmasked_ptr = channel->vmasked;
  araModel.vtype_ptr = channel->vtype;
  araModel.araUnit_ptr = channel->araUnit;
  araModel.araOps_ptr = channel->araOps;
  araModel.lsWidth_ptr = channel->lsWidth;

  divider.rs1_data_ptr = channel->rs1_data;
  divider.rs2_data_ptr = channel->rs2_data;

  divider_u.rs1_data_ptr = channel->rs1_data;
  divider_u.rs2_data_ptr = channel->rs2_data;

  dCacheModel.addr_ptr = channel->addr;

  araAnswerDelay.araAns_ptr = channel->araAns;
  araAnswerDelay.vtype_ptr = channel->vtype;
  araAnswerDelay.vl_ptr = channel->vl;
  araAnswerDelay.lsWidth_ptr = channel->lsWidth;

  araExecDelay.araUnit_ptr = channel->araUnit;
  araExecDelay.araExec_ptr = channel->araExec;
  araExecDelay.vtype_ptr = channel->vtype;
  araExecDelay.vl_ptr = channel->vl;
  araExecDelay.lsWidth_ptr = channel->lsWidth;
  araExecDelay.sldOffset_ptr = channel->sldOffset;

}

uint64_t Ara_zvl2048b_PerformanceModel::getCycleCount(void)
{
  
  return std::max({
    PC_stage 
    ,IF_stage.get(1)
    ,IF_substage_0
    ,IF_substage_1
    ,IF_substage_2
    ,IQ_stage.get(1)
    ,ID_stage
    ,IS_stage
    ,EX_stage.get(1)
    ,EX_substage_alu
    ,EX_substage_mul_i
    ,EX_substage_mul_o
    ,EX_substage_div
    ,EX_substage_lCtrl
    ,EX_substage_dCache
    ,EX_substage_lUnit
    ,EX_substage_sCtrl
    ,EX_substage_sUnit
    ,A_DISP_stg.get(1)
    ,COM_stage.get(1)
    ,A_SEQ_stg.get(1)
    ,A_VALU_stg.get(1)
    ,A_VMFPU_stg.get(1)
    ,A_VLDU_stg.get(1)
    ,A_VSTU_stg.get(1)
    ,A_SLDU_stg.get(1)
    ,A_MASKU_stg
    ,A_DONE_stg.get(1)
  });
}

std::string Ara_zvl2048b_PerformanceModel::getPipelineStream(void)
{
  std::stringstream ret_strs;
  
  ret_strs << PC_stage; 
  ret_strs << "," << IF_stage.get(1);
  ret_strs << "," << IQ_stage.get(1);
  ret_strs << "," << ID_stage;
  ret_strs << "," << IS_stage;
  ret_strs << "," << EX_stage.get(1);
  ret_strs << "," << A_DISP_stg.get(1);
  ret_strs << "," << COM_stage.get(1);
  ret_strs << "," << A_SEQ_stg.get(1);
  ret_strs << "," << A_VALU_stg.get(1);
  ret_strs << "," << A_VMFPU_stg.get(1);
  ret_strs << "," << A_VLDU_stg.get(1);
  ret_strs << "," << A_VSTU_stg.get(1);
  ret_strs << "," << A_SLDU_stg.get(1);
  ret_strs << "," << A_MASKU_stg;
  ret_strs << "," << A_DONE_stg.get(1);
  ret_strs << std::endl;
  return ret_strs.str();
}

std::string Ara_zvl2048b_PerformanceModel::getPrintHeader(void)
{
  std::stringstream ret_strs;
  
  ret_strs << "PC_stage"; 
  ret_strs << "," << "IF_stage";
  ret_strs << "," << "IQ_stage";
  ret_strs << "," << "ID_stage";
  ret_strs << "," << "IS_stage";
  ret_strs << "," << "EX_stage";
  ret_strs << "," << "A_DISP_stg";
  ret_strs << "," << "COM_stage";
  ret_strs << "," << "A_SEQ_stg";
  ret_strs << "," << "A_VALU_stg";
  ret_strs << "," << "A_VMFPU_stg";
  ret_strs << "," << "A_VLDU_stg";
  ret_strs << "," << "A_VSTU_stg";
  ret_strs << "," << "A_SLDU_stg";
  ret_strs << "," << "A_MASKU_stg";
  ret_strs << "," << "A_DONE_stg";
  ret_strs << std::endl;
  return ret_strs.str();
}

} // namespace Ara_zvl2048b