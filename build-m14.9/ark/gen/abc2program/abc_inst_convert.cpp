/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "common/abc_code_converter.h"
#include "proto_data_accessor-inl.h"
#include "method_data_accessor-inl.h"

namespace panda::abc2program {

pandasm::Ins *AbcCodeConverter::BytecodeInstructionToPandasmInstruction(BytecodeInstruction bc_ins,
                                                                       panda_file::File::EntityId method_id) const
{
    auto opcode = BytecodeOpcodeToPandasmOpcode(bc_ins.GetOpcode());
    std::vector<uint16_t> regs;
    std::vector<pandasm::IType> imms;
    std::vector<std::string> ids;

    const BytecodeInstruction::Format format = bc_ins.GetFormat();

    switch (bc_ins.GetOpcode()) {
        case BytecodeInstruction::Opcode::LDUNDEFINED:
            break;
        case BytecodeInstruction::Opcode::LDNULL:
            break;
        case BytecodeInstruction::Opcode::LDTRUE:
            break;
        case BytecodeInstruction::Opcode::LDFALSE:
            break;
        case BytecodeInstruction::Opcode::CREATEEMPTYOBJECT:
            break;
        case BytecodeInstruction::Opcode::CREATEEMPTYARRAY_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CREATEARRAYWITHBUFFER_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::CREATEOBJECTWITHBUFFER_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::NEWOBJRANGE_IMM8_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::NEWLEXENV_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::ADD2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::SUB2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::MUL2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DIV2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::MOD2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::EQ_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::NOTEQ_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LESS_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LESSEQ_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::GREATER_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::GREATEREQ_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::SHL2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::SHR2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::ASHR2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::AND2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::OR2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::XOR2_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::EXP_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::TYPEOF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::TONUMBER_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::TONUMERIC_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::NEG_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::NOT_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::INC_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEC_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::ISTRUE:
            break;
        case BytecodeInstruction::Opcode::ISFALSE:
            break;
        case BytecodeInstruction::Opcode::ISIN_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::INSTANCEOF_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STRICTNOTEQ_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STRICTEQ_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLARG0_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLARG1_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLARGS2_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLARGS3_IMM8_V8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::CALLTHIS0_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLTHIS1_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLTHIS2_IMM8_V8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::CALLTHIS3_IMM8_V8_V8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            regs.push_back(bc_ins.GetVReg(3));
            break;
        case BytecodeInstruction::Opcode::CALLTHISRANGE_IMM8_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::SUPERCALLTHISRANGE_IMM8_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEFINEFUNC_IMM8_ID16_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_IMM8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEFINEMETHOD_IMM8_ID16_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_IMM8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEFINECLASSWITHBUFFER_IMM8_ID16_ID16_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_ID16_IMM16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            ids.push_back(IDToString(bc_ins, method_id, 1));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_ID16_IMM16_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::GETNEXTPROPNAME_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LDOBJBYVALUE_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STOBJBYVALUE_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::LDSUPERBYVALUE_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LDOBJBYINDEX_IMM8_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::STOBJBYINDEX_IMM8_V8_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_IMM16, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::LDLEXVAR_IMM4_IMM4:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM4_IMM4, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM4_IMM4, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::STLEXVAR_IMM4_IMM4:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM4_IMM4, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM4_IMM4, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::LDA_STR_ID16:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::TRYLDGLOBALBYNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::TRYSTGLOBALBYNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::LDGLOBALVAR_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::LDOBJBYNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STOBJBYNAME_IMM8_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::MOV_V4_V4:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::MOV_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::LDSUPERBYNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STCONSTTOGLOBALRECORD_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STTOGLOBALRECORD_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::LDTHISBYNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STTHISBYNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::LDTHISBYVALUE_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::STTHISBYVALUE_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::JMP_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JMP_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQZ_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQZ_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNEZ_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQZ_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQZ_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQNULL_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNENULL_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQNULL_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQNULL_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQUNDEFINED_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNEUNDEFINED_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQUNDEFINED_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQUNDEFINED_IMM8:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQ_V8_IMM8:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNE_V8_IMM8:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQ_V8_IMM8:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQ_V8_IMM8:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM8, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::LDA_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STA_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LDAI_IMM32:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM32, 0, true>()));
            break;
        case BytecodeInstruction::Opcode::FLDAI_IMM64:
            imms.push_back(bit_cast<double>(bc_ins.GetImm<BytecodeInstruction::Format::IMM64, 0, true>()));
            break;
        case BytecodeInstruction::Opcode::RETURN:
            break;
        case BytecodeInstruction::Opcode::RETURNUNDEFINED:
            break;
        case BytecodeInstruction::Opcode::GETPROPITERATOR:
            break;
        case BytecodeInstruction::Opcode::GETITERATOR_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CLOSEITERATOR_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::POPLEXENV:
            break;
        case BytecodeInstruction::Opcode::LDNAN:
            break;
        case BytecodeInstruction::Opcode::LDINFINITY:
            break;
        case BytecodeInstruction::Opcode::GETUNMAPPEDARGS:
            break;
        case BytecodeInstruction::Opcode::LDGLOBAL:
            break;
        case BytecodeInstruction::Opcode::LDNEWTARGET:
            break;
        case BytecodeInstruction::Opcode::LDTHIS:
            break;
        case BytecodeInstruction::Opcode::LDHOLE:
            break;
        case BytecodeInstruction::Opcode::CREATEREGEXPWITHLITERAL_IMM8_ID16_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_IMM8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::CREATEREGEXPWITHLITERAL_IMM16_ID16_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_IMM8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRANGE_IMM8_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEFINEFUNC_IMM16_ID16_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_IMM8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEFINECLASSWITHBUFFER_IMM16_ID16_ID16_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_ID16_IMM16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            ids.push_back(IDToString(bc_ins, method_id, 1));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_ID16_IMM16_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::GETTEMPLATEOBJECT_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::SETOBJECTWITHPROTO_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STOWNBYVALUE_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::STOWNBYINDEX_IMM8_V8_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_IMM16, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::STOWNBYNAME_IMM8_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::GETMODULENAMESPACE_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::STMODULEVAR_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::LDLOCALMODULEVAR_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::LDEXTERNALMODULEVAR_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::STGLOBALVAR_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::CREATEEMPTYARRAY_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CREATEARRAYWITHBUFFER_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::CREATEOBJECTWITHBUFFER_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::NEWOBJRANGE_IMM16_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::TYPEOF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::LDOBJBYVALUE_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STOBJBYVALUE_IMM16_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::LDSUPERBYVALUE_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LDOBJBYINDEX_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::STOBJBYINDEX_IMM16_V8_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_IMM16, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::LDLEXVAR_IMM8_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::STLEXVAR_IMM8_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::TRYLDGLOBALBYNAME_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::TRYSTGLOBALBYNAME_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STOWNBYNAMEWITHNAMESET_IMM8_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::MOV_V16_V16:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::LDOBJBYNAME_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STOBJBYNAME_IMM16_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LDSUPERBYNAME_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::LDTHISBYNAME_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STTHISBYNAME_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::LDTHISBYVALUE_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::STTHISBYVALUE_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::ASYNCGENERATORREJECT_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::JMP_IMM32:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM32, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::STOWNBYVALUEWITHNAMESET_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::JEQZ_IMM32:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM32, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNEZ_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNEZ_IMM32:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM32, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQZ_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQZ_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQNULL_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNENULL_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQNULL_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQNULL_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQUNDEFINED_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNEUNDEFINED_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQUNDEFINED_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQUNDEFINED_IMM16:
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JEQ_V8_IMM16:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNE_V8_IMM16:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JSTRICTEQ_V8_IMM16:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::JNSTRICTEQ_V8_IMM16:
            regs.push_back(bc_ins.GetVReg(0));
            ids.push_back(std::to_string(static_cast<int32_t>(bc_ins.GetImm<BytecodeInstruction::Format::V8_IMM16, 0, true>())));
            break;
        case BytecodeInstruction::Opcode::GETITERATOR_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CLOSEITERATOR_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::LDSYMBOL:
            break;
        case BytecodeInstruction::Opcode::ASYNCFUNCTIONENTER:
            break;
        case BytecodeInstruction::Opcode::LDFUNCTION:
            break;
        case BytecodeInstruction::Opcode::DEBUGGER:
            break;
        case BytecodeInstruction::Opcode::CREATEGENERATOROBJ_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CREATEITERRESULTOBJ_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CREATEOBJECTWITHEXCLUDEDKEYS_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::NEWOBJAPPLY_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::NEWOBJAPPLY_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::NEWLEXENVWITHNAME_IMM8_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::CREATEASYNCGENERATOROBJ_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::ASYNCGENERATORRESOLVE_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::SUPERCALLSPREAD_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::APPLY_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::SUPERCALLARROWRANGE_IMM8_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEFINEGETTERSETTERBYVALUE_V8_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            regs.push_back(bc_ins.GetVReg(3));
            break;
        case BytecodeInstruction::Opcode::DYNAMICIMPORT:
            break;
        case BytecodeInstruction::Opcode::DEFINEMETHOD_IMM16_ID16_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_IMM8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::RESUMEGENERATOR:
            break;
        case BytecodeInstruction::Opcode::GETRESUMEMODE:
            break;
        case BytecodeInstruction::Opcode::GETTEMPLATEOBJECT_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DELOBJPROP_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::SUSPENDGENERATOR_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::ASYNCFUNCTIONAWAITUNCAUGHT_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::COPYDATAPROPERTIES_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STARRAYSPREAD_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::SETOBJECTWITHPROTO_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STOWNBYVALUE_IMM16_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::STSUPERBYVALUE_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::STSUPERBYVALUE_IMM16_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::STOWNBYINDEX_IMM16_V8_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_IMM16, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::STOWNBYNAME_IMM16_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::ASYNCFUNCTIONRESOLVE_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::ASYNCFUNCTIONREJECT_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::COPYRESTARGS_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::STSUPERBYNAME_IMM8_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STSUPERBYNAME_IMM16_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::STOWNBYVALUEWITHNAMESET_IMM16_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::LDBIGINT_ID16:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::STOWNBYNAMEWITHNAMESET_IMM16_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM16_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::NOP:
            break;
        case BytecodeInstruction::Opcode::SETGENERATORSTATE_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::GETASYNCITERATOR_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::LDPRIVATEPROPERTY_IMM8_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16, 1, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16, 2, false>()));
            break;
        case BytecodeInstruction::Opcode::STPRIVATEPROPERTY_IMM8_IMM16_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16_V8, 1, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16_V8, 2, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::TESTIN_IMM8_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16, 1, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_IMM16_IMM16, 2, false>()));
            break;
        case BytecodeInstruction::Opcode::DEFINEFIELDBYNAME_IMM8_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEFINEPROPERTYBYNAME_IMM8_ID16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::IMM8_ID16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_NOTIFYCONCURRENTRESULT_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDLEXENV_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::WIDE_CREATEOBJECTWITHEXCLUDEDKEYS_PREF_IMM16_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::THROW_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_DEFINEFIELDBYVALUE_PREF_IMM8_V8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_V8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_POPLEXENV_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::WIDE_NEWOBJRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::THROW_NOTEXISTS_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_DEFINEFIELDBYINDEX_PREF_IMM8_IMM32_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM32_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM32_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_GETITERATORNEXT_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::WIDE_NEWLEXENV_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::THROW_PATTERNNONCOERCIBLE_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_TOPROPERTYKEY_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CREATEARRAYWITHBUFFER_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::WIDE_NEWLEXENVWITHNAME_PREF_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::THROW_DELETESUPERPROPERTY_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_CREATEPRIVATEPROPERTY_PREF_IMM16_ID16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_ID16, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CREATEOBJECTWITHBUFFER_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::WIDE_CALLRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::THROW_CONSTASSIGNMENT_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_DEFINEPRIVATEPROPERTY_PREF_IMM8_IMM16_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM16_IMM16_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM16_IMM16_V8, 1, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM16_IMM16_V8, 2, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_TONUMBER_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_CALLTHISRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::THROW_IFNOTOBJECT_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_CALLINIT_PREF_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_TONUMERIC_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_SUPERCALLTHISRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::THROW_UNDEFINEDIFHOLE_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_DEFINESENDABLECLASS_PREF_IMM16_ID16_ID16_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_ID16_ID16_IMM16_V8, 0, false>()));
            ids.push_back(IDToString(bc_ins, method_id, 0));
            ids.push_back(IDToString(bc_ins, method_id, 1));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_ID16_ID16_IMM16_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_NEG_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_SUPERCALLARROWRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::THROW_IFSUPERNOTCORRECTCALL_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDSENDABLECLASS_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_NOT_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_LDOBJBYINDEX_PREF_IMM32:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM32, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::THROW_IFSUPERNOTCORRECTCALL_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDSENDABLEEXTERNALMODULEVAR_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_INC_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_STOBJBYINDEX_PREF_V8_IMM32:
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_V8_IMM32, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::THROW_UNDEFINEDIFHOLEWITHNAME_PREF_ID16:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDELDSENDABLEEXTERNALMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_DEC_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_STOWNBYINDEX_PREF_V8_IMM32:
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_V8_IMM32, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_NEWSENDABLEENV_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLARG0_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_COPYRESTARGS_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDENEWSENDABLEENV_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLARG1_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::WIDE_LDLEXVAR_PREF_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_STSENDABLEVAR_PREF_IMM4_IMM4:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM4_IMM4, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM4_IMM4, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLARGS2_PREF_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::WIDE_STLEXVAR_PREF_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_STSENDABLEVAR_PREF_IMM8_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLARGS3_PREF_V8_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            regs.push_back(bc_ins.GetVReg(3));
            break;
        case BytecodeInstruction::Opcode::WIDE_GETMODULENAMESPACE_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDESTSENDABLEVAR_PREF_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_STMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDSENDABLEVAR_PREF_IMM4_IMM4:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM4_IMM4, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM4_IMM4, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLSPREAD_PREF_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::WIDE_LDLOCALMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDSENDABLEVAR_PREF_IMM8_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM8, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CALLTHISRANGE_PREF_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_V8, 0, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_LDEXTERNALMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDELDSENDABLEVAR_PREF_IMM16_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16, 1, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_DEFINECLASSWITHBUFFER_PREF_ID16_IMM16_IMM16_V8_V8:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_ID16_IMM16_IMM16_V8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_ID16_IMM16_IMM16_V8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::WIDE_LDPATCHVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_ISTRUE_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_RESUMEGENERATOR_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::WIDE_STPATCHVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_ISFALSE_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_GETRESUMEMODE_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDLAZYMODULEVAR_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_GETTEMPLATEOBJECT_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDELDLAZYMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_DELOBJPROP_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDLAZYSENDABLEMODULEVAR_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_SUSPENDGENERATOR_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDELDLAZYSENDABLEMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_ASYNCFUNCTIONAWAITUNCAUGHT_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_SUPERCALLFORWARDALLARGS_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_COPYDATAPROPERTIES_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_LDSENDABLELOCALMODULEVAR_PREF_IMM8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_SETOBJECTWITHPROTO_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::CALLRUNTIME_WIDELDSENDABLELOCALMODULEVAR_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDOBJBYVALUE_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDSUPERBYVALUE_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDOBJBYINDEX_PREF_V8_IMM32:
            regs.push_back(bc_ins.GetVReg(0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_V8_IMM32, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_ASYNCFUNCTIONRESOLVE_PREF_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_ASYNCFUNCTIONREJECT_PREF_V8_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            regs.push_back(bc_ins.GetVReg(2));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STLEXVAR_PREF_IMM4_IMM4_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM4_IMM4_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM4_IMM4_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STLEXVAR_PREF_IMM8_IMM8_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM8_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM8_IMM8_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STLEXVAR_PREF_IMM16_IMM16_V8:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16_V8, 0, false>()));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16_IMM16_V8, 1, false>()));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_GETMODULENAMESPACE_PREF_ID32:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STMODULEVAR_PREF_ID32:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDOBJBYNAME_PREF_ID32_V8:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDSUPERBYNAME_PREF_ID32_V8:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDMODULEVAR_PREF_ID32_IMM8:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_ID32_IMM8, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STCONSTTOGLOBALRECORD_PREF_ID32:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STLETTOGLOBALRECORD_PREF_ID32:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_STCLASSTOGLOBALRECORD_PREF_ID32:
            ids.push_back(IDToString(bc_ins, method_id, 0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_LDHOMEOBJECT_PREF_NONE:
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_CREATEOBJECTHAVINGMETHOD_PREF_IMM16:
            imms.push_back(static_cast<int64_t>(bc_ins.GetImm<BytecodeInstruction::Format::PREF_IMM16, 0, false>()));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_DYNAMICIMPORT_PREF_V8:
            regs.push_back(bc_ins.GetVReg(0));
            break;
        case BytecodeInstruction::Opcode::DEPRECATED_ASYNCGENERATORREJECT_PREF_V8_V8:
            regs.push_back(bc_ins.GetVReg(0));
            regs.push_back(bc_ins.GetVReg(1));
            break;
        default:
            break;
    }

    if ((pandasm::INST_FLAGS_TABLE[static_cast<size_t>(opcode)] & pandasm::InstFlags::CALL) != 0) {
        // clearing excessive arguments if there are any
        // if format has ID in it - receive it. else instruction is indirect call and id = method_id
        panda_file::File::EntityId id;

        if (bc_ins.HasId(format, 0)) {
            auto idx = bc_ins.GetId().AsIndex();
            id = file_.ResolveMethodIndex(method_id, idx);
        } else {
            id = method_id;
        }
        
        panda_file::MethodDataAccessor mda(file_, id);
        panda_file::ProtoDataAccessor pda(file_, mda.GetProtoId());

        int overhead;

        if (mda.IsStatic()) {
            overhead = regs.size() - pda.GetNumArgs();
        } else {
            overhead = regs.size() - pda.GetNumArgs() - 1;
        }
        if (overhead < 0 || overhead > static_cast<int>(regs.size())) {
            auto *ins = pandasm::Ins::CreateIns(opcode, regs, imms, ids);
            LOG(ERROR, ABC2PROGRAM)
                << "> error encountered in code of " << std::dec << method_id.GetOffset() << " ("
                << "0x" << std::hex << method_id.GetOffset() << ") while disassembling call <" << ins->ToString("")
                << ">. Invalid method id given or corrupted: calculated overhead (difference "
                   "between amount of registers specified by instruction format and amount of function's arguments) "
                   "exceeds number of registers specified in ISA or is lesser than 0!";
            delete ins;
            return nullptr;
        }

        for (int i = 0; i < overhead; i++) {
            regs.pop_back();
        }
    }

    return pandasm::Ins::CreateIns(opcode, regs, imms, ids);
}

}  // namespace panda::abc2program
