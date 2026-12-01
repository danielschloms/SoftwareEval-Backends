/*
 * Copyright 2022 Chair of EDA, Technical University of Munich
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

/********************* AUTO GENERATE FILE (create by Trace-Generator) *********************/

#include "Ara_zvl2048b_Printer.h"

#include "Printer.h"

#include "Ara_zvl2048b_Channel.h"

#include <iostream>
#include <iomanip>

extern InstructionPrinterSet* Ara_zvl2048b_InstrPrinterSet;

Ara_zvl2048b_Printer::Ara_zvl2048b_Printer(): Printer("Ara_zvl2048b_Printer", Ara_zvl2048b_InstrPrinterSet)
{}

void Ara_zvl2048b_Printer::connectChannel(Channel* ch_)
{
  Ara_zvl2048b_Channel* channel = static_cast<Ara_zvl2048b_Channel*>(ch_);
  
  rs1_ptr = channel->rs1;
  rs2_ptr = channel->rs2;
  rd_ptr = channel->rd;
  pc_ptr = channel->pc;
  brTarget_ptr = channel->brTarget;
  imm_ptr = channel->imm;
  vs1_ptr = channel->vs1;
  vs2_ptr = channel->vs2;
  vs3_ptr = channel->vs3;
  vd_ptr = channel->vd;
  vmasked_ptr = channel->vmasked;
  vtype_ptr = channel->vtype;
  araUnit_ptr = channel->araUnit;
  araOps_ptr = channel->araOps;
  lsWidth_ptr = channel->lsWidth;
  rs1_data_ptr = channel->rs1_data;
  rs2_data_ptr = channel->rs2_data;
  addr_ptr = channel->addr;
  araAns_ptr = channel->araAns;
  vl_ptr = channel->vl;
  araExec_ptr = channel->araExec;
  sldOffset_ptr = channel->sldOffset;
}

std::string Ara_zvl2048b_Printer::getPrintHeader(void)
{
  std::stringstream caption_strs;	
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "rs1" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "rs2" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "rd" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "pc" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "brTarget" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "imm" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vs1" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vs2" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vs3" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vd" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vmasked" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vtype" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "araUnit" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "araOps" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "lsWidth" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "rs1_data" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "rs2_data" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "addr" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "araAns" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "vl" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "araExec" << " | ";
  caption_strs << std::setfill(' ') << std::setw(18) << std::left << "sldOffset" << " | ";

  return caption_strs.str();
}