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
                   
#ifndef SWEVAL_BACKENDS_ARA_ZVL2048B_PRINTER_H
#define SWEVAL_BACKENDS_ARA_ZVL2048B_PRINTER_H

#include "Printer.h"

#include "Channel.h"

#include <string>
#include <cstdint>

class Ara_zvl2048b_Printer : public Printer
{
public:

  Ara_zvl2048b_Printer();

  virtual void connectChannel(Channel*);
  virtual std::string getPrintHeader(void);

  uint64_t get_rs1(void){ return rs1_ptr[instrIndex]; };
  uint64_t get_rs2(void){ return rs2_ptr[instrIndex]; };
  uint64_t get_rd(void){ return rd_ptr[instrIndex]; };
  uint64_t get_pc(void){ return pc_ptr[instrIndex]; };
  uint64_t get_brTarget(void){ return brTarget_ptr[instrIndex]; };
  uint64_t get_imm(void){ return imm_ptr[instrIndex]; };
  uint64_t get_vs1(void){ return vs1_ptr[instrIndex]; };
  uint64_t get_vs2(void){ return vs2_ptr[instrIndex]; };
  uint64_t get_vs3(void){ return vs3_ptr[instrIndex]; };
  uint64_t get_vd(void){ return vd_ptr[instrIndex]; };
  uint64_t get_vmasked(void){ return vmasked_ptr[instrIndex]; };
  uint64_t get_vtype(void){ return vtype_ptr[instrIndex]; };
  uint64_t get_araUnit(void){ return araUnit_ptr[instrIndex]; };
  uint64_t get_araOps(void){ return araOps_ptr[instrIndex]; };
  uint64_t get_lsWidth(void){ return lsWidth_ptr[instrIndex]; };
  uint64_t get_rs1_data(void){ return rs1_data_ptr[instrIndex]; };
  uint64_t get_rs2_data(void){ return rs2_data_ptr[instrIndex]; };
  uint64_t get_addr(void){ return addr_ptr[instrIndex]; };
  uint64_t get_araAns(void){ return araAns_ptr[instrIndex]; };
  uint64_t get_vl(void){ return vl_ptr[instrIndex]; };
  uint64_t get_araExec(void){ return araExec_ptr[instrIndex]; };
  uint64_t get_sldOffset(void){ return sldOffset_ptr[instrIndex]; };

private:

  uint64_t* rs1_ptr;
  uint64_t* rs2_ptr;
  uint64_t* rd_ptr;
  uint64_t* pc_ptr;
  uint64_t* brTarget_ptr;
  uint64_t* imm_ptr;
  uint64_t* vs1_ptr;
  uint64_t* vs2_ptr;
  uint64_t* vs3_ptr;
  uint64_t* vd_ptr;
  uint64_t* vmasked_ptr;
  uint64_t* vtype_ptr;
  uint64_t* araUnit_ptr;
  uint64_t* araOps_ptr;
  uint64_t* lsWidth_ptr;
  uint64_t* rs1_data_ptr;
  uint64_t* rs2_data_ptr;
  uint64_t* addr_ptr;
  uint64_t* araAns_ptr;
  uint64_t* vl_ptr;
  uint64_t* araExec_ptr;
  uint64_t* sldOffset_ptr;
};

#endif // SWEVAL_BACKENDS_ARA_ZVL2048B_PRINTER_H