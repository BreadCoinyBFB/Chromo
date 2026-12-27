/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "assembly-ins.h"
#include "mangling.h"

namespace panda::pandasm {
bool Ins::Emit(BytecodeEmitter &emitter, const InsPtr &ins, panda_file::MethodItem *method,
    const std::unordered_map<std::string, panda_file::BaseMethodItem *> &methods,
    const std::unordered_map<std::string, panda_file::BaseFieldItem *> &fields,
    const std::unordered_map<std::string, panda_file::BaseClassItem *> &classes,
    const std::unordered_map<std::string, panda_file::StringItem *> &strings,
    const std::unordered_map<std::string, panda_file::LiteralArrayItem *> &literalarrays,
    const std::unordered_map<std::string_view, panda::Label>& labels)
{
    if (!ins->IsValidToEmit()) {
        std::cerr << "Invalid instruction: " << ins->ToString() << std::endl;
        LOG(FATAL, ASSEMBLER);
    }
    switch(ins->opcode) {
    case Opcode::LDUNDEFINED: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldundefined();
        break;
    }
    case Opcode::LDNULL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldnull();
        break;
    }
    case Opcode::LDTRUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldtrue();
        break;
    }
    case Opcode::LDFALSE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldfalse();
        break;
    }
    case Opcode::CREATEEMPTYOBJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Createemptyobject();
        break;
    }
    case Opcode::CREATEEMPTYARRAY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Createemptyarray(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CREATEARRAYWITHBUFFER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (literalarrays.find(ids[0]) == literalarrays.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Createarraywithbuffer(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), literalarrays.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::CREATEOBJECTWITHBUFFER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (literalarrays.find(ids[0]) == literalarrays.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Createobjectwithbuffer(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), literalarrays.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::NEWOBJRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Newobjrange(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::NEWLEXENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Newlexenv(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::ADD2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Add2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::SUB2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Sub2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::MUL2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Mul2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::DIV2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Div2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::MOD2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Mod2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::EQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Eq(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::NOTEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Noteq(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::LESS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Less(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::LESSEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Lesseq(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::GREATER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Greater(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::GREATEREQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Greatereq(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::SHL2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Shl2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::SHR2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Shr2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::ASHR2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Ashr2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::AND2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.And2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::OR2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Or2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::XOR2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Xor2(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::EXP: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Exp(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::TYPEOF: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Typeof(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::TONUMBER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Tonumber(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::TONUMERIC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Tonumeric(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::NEG: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Neg(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::NOT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Not(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::INC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Inc(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Dec(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::ISTRUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Istrue();
        break;
    }
    case Opcode::ISFALSE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Isfalse();
        break;
    }
    case Opcode::ISIN: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Isin(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::INSTANCEOF: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Instanceof(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::STRICTNOTEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Strictnoteq(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::STRICTEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Stricteq(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::CALLARG0: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Callarg0(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLARG1: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Callarg1(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::CALLARGS2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Callargs2(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::CALLARGS3: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3 || imms.size() < 1) {
            return false;
        }
        emitter.Callargs3(std::get<int64_t>(imms[0]), regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::CALLTHIS0: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Callthis0(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::CALLTHIS1: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Callthis1(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::CALLTHIS2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3 || imms.size() < 1) {
            return false;
        }
        emitter.Callthis2(std::get<int64_t>(imms[0]), regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::CALLTHIS3: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 4 || imms.size() < 1) {
            return false;
        }
        emitter.Callthis3(std::get<int64_t>(imms[0]), regs[0], regs[1], regs[2], regs[3]);
        break;
    }
    case Opcode::CALLTHISRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Callthisrange(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::SUPERCALLTHISRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Supercallthisrange(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::DEFINEFUNC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (methods.find(ids[0]) == methods.cend())) {
            return false;
        }
        if (imms.size() < 2) {
            return false;
        }
        emitter.Definefunc(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), methods.find(ids[0])->second->GetIndex(method), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEFINEMETHOD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (methods.find(ids[0]) == methods.cend())) {
            return false;
        }
        if (imms.size() < 2) {
            return false;
        }
        emitter.Definemethod(std::get<int64_t>(imms[0]), methods.find(ids[0])->second->GetIndex(method), std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEFINECLASSWITHBUFFER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (methods.find(ids[0]) == methods.cend())) {
            return false;
        }
        if ((ids.size() == 0) || (literalarrays.find(ids[1]) == literalarrays.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Defineclasswithbuffer(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), methods.find(ids[0])->second->GetIndex(method), literalarrays.find(ids[1])->second->GetIndex(method), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::GETNEXTPROPNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Getnextpropname(regs[0]);
        break;
    }
    case Opcode::LDOBJBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Ldobjbyvalue(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::STOBJBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Stobjbyvalue(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::LDSUPERBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Ldsuperbyvalue(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::LDOBJBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.Ldobjbyindex(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::STOBJBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Stobjbyindex(std::get<int64_t>(imms[0]), regs[0], std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::LDLEXVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.Ldlexvar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::STLEXVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.Stlexvar(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::LDA_STR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.LdaStr(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::TRYLDGLOBALBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Tryldglobalbyname(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::TRYSTGLOBALBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Trystglobalbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::LDGLOBALVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldglobalvar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::LDOBJBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldobjbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::STOBJBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Stobjbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::MOV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.Mov(regs[0], regs[1]);
        break;
    }
    case Opcode::LDSUPERBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldsuperbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::STCONSTTOGLOBALRECORD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Stconsttoglobalrecord(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::STTOGLOBALRECORD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Sttoglobalrecord(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::LDTHISBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldthisbyname(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::STTHISBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Stthisbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::LDTHISBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldthisbyvalue(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::STTHISBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Stthisbyvalue(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::JMP: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jmp(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JEQZ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jeqz(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNEZ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jnez(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JSTRICTEQZ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jstricteqz(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNSTRICTEQZ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jnstricteqz(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JEQNULL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jeqnull(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNENULL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jnenull(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JSTRICTEQNULL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jstricteqnull(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNSTRICTEQNULL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jnstricteqnull(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JEQUNDEFINED: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jequndefined(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNEUNDEFINED: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jneundefined(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JSTRICTEQUNDEFINED: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jstrictequndefined(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNSTRICTEQUNDEFINED: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        emitter.Jnstrictequndefined(labels.find(ids[0])->second);
        break;
    }
    case Opcode::JEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        if (regs.size() < 1) {
            return false;
        }
        emitter.Jeq(regs[0], labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        if (regs.size() < 1) {
            return false;
        }
        emitter.Jne(regs[0], labels.find(ids[0])->second);
        break;
    }
    case Opcode::JSTRICTEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        if (regs.size() < 1) {
            return false;
        }
        emitter.Jstricteq(regs[0], labels.find(ids[0])->second);
        break;
    }
    case Opcode::JNSTRICTEQ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (labels.find(ids[0]) == labels.cend())) {
            return false;
        }
        if (regs.size() < 1) {
            return false;
        }
        emitter.Jnstricteq(regs[0], labels.find(ids[0])->second);
        break;
    }
    case Opcode::LDA: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Lda(regs[0]);
        break;
    }
    case Opcode::STA: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Sta(regs[0]);
        break;
    }
    case Opcode::LDAI: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldai(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::FLDAI: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Fldai(bit_cast<int64_t, double>(static_cast<double>(std::get<double>(imms[0]))));
        break;
    }
    case Opcode::RETURN: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Return();
        break;
    }
    case Opcode::RETURNUNDEFINED: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Returnundefined();
        break;
    }
    case Opcode::GETPROPITERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Getpropiterator();
        break;
    }
    case Opcode::GETITERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Getiterator(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CLOSEITERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Closeiterator(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::POPLEXENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Poplexenv();
        break;
    }
    case Opcode::LDNAN: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldnan();
        break;
    }
    case Opcode::LDINFINITY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldinfinity();
        break;
    }
    case Opcode::GETUNMAPPEDARGS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Getunmappedargs();
        break;
    }
    case Opcode::LDGLOBAL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldglobal();
        break;
    }
    case Opcode::LDNEWTARGET: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldnewtarget();
        break;
    }
    case Opcode::LDTHIS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldthis();
        break;
    }
    case Opcode::LDHOLE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldhole();
        break;
    }
    case Opcode::CREATEREGEXPWITHLITERAL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 2) {
            return false;
        }
        emitter.Createregexpwithliteral(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::CALLRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Callrange(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::GETTEMPLATEOBJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Gettemplateobject(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::SETOBJECTWITHPROTO: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Setobjectwithproto(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::STOWNBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Stownbyvalue(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::STOWNBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Stownbyindex(std::get<int64_t>(imms[0]), regs[0], std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::STOWNBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Stownbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::GETMODULENAMESPACE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Getmodulenamespace(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::STMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Stmodulevar(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::LDLOCALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldlocalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::LDEXTERNALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Ldexternalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::STGLOBALVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Stglobalvar(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::STOWNBYNAMEWITHNAMESET: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Stownbynamewithnameset(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::ASYNCGENERATORREJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Asyncgeneratorreject(regs[0]);
        break;
    }
    case Opcode::STOWNBYVALUEWITHNAMESET: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Stownbyvaluewithnameset(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::LDSYMBOL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldsymbol();
        break;
    }
    case Opcode::ASYNCFUNCTIONENTER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Asyncfunctionenter();
        break;
    }
    case Opcode::LDFUNCTION: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Ldfunction();
        break;
    }
    case Opcode::DEBUGGER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Debugger();
        break;
    }
    case Opcode::CREATEGENERATOROBJ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Creategeneratorobj(regs[0]);
        break;
    }
    case Opcode::CREATEITERRESULTOBJ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.Createiterresultobj(regs[0], regs[1]);
        break;
    }
    case Opcode::CREATEOBJECTWITHEXCLUDEDKEYS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Createobjectwithexcludedkeys(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::NEWOBJAPPLY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Newobjapply(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::NEWLEXENVWITHNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (literalarrays.find(ids[0]) == literalarrays.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.Newlexenvwithname(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), literalarrays.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::CREATEASYNCGENERATOROBJ: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Createasyncgeneratorobj(regs[0]);
        break;
    }
    case Opcode::ASYNCGENERATORRESOLVE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3) {
            return false;
        }
        emitter.Asyncgeneratorresolve(regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::SUPERCALLSPREAD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Supercallspread(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::APPLY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Apply(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::SUPERCALLARROWRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.Supercallarrowrange(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::DEFINEGETTERSETTERBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 4) {
            return false;
        }
        emitter.Definegettersetterbyvalue(regs[0], regs[1], regs[2], regs[3]);
        break;
    }
    case Opcode::DYNAMICIMPORT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Dynamicimport();
        break;
    }
    case Opcode::RESUMEGENERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Resumegenerator();
        break;
    }
    case Opcode::GETRESUMEMODE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Getresumemode();
        break;
    }
    case Opcode::DELOBJPROP: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Delobjprop(regs[0]);
        break;
    }
    case Opcode::SUSPENDGENERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Suspendgenerator(regs[0]);
        break;
    }
    case Opcode::ASYNCFUNCTIONAWAITUNCAUGHT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Asyncfunctionawaituncaught(regs[0]);
        break;
    }
    case Opcode::COPYDATAPROPERTIES: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Copydataproperties(regs[0]);
        break;
    }
    case Opcode::STARRAYSPREAD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.Starrayspread(regs[0], regs[1]);
        break;
    }
    case Opcode::STSUPERBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.Stsuperbyvalue(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::ASYNCFUNCTIONRESOLVE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Asyncfunctionresolve(regs[0]);
        break;
    }
    case Opcode::ASYNCFUNCTIONREJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.Asyncfunctionreject(regs[0]);
        break;
    }
    case Opcode::COPYRESTARGS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Copyrestargs(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::STSUPERBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Stsuperbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::LDBIGINT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.Ldbigint(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::NOP: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Nop();
        break;
    }
    case Opcode::SETGENERATORSTATE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Setgeneratorstate(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::GETASYNCITERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.Getasynciterator(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::LDPRIVATEPROPERTY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 3) {
            return false;
        }
        emitter.Ldprivateproperty(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), std::get<int64_t>(imms[2]));
        break;
    }
    case Opcode::STPRIVATEPROPERTY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 3) {
            return false;
        }
        emitter.Stprivateproperty(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), std::get<int64_t>(imms[2]), regs[0]);
        break;
    }
    case Opcode::TESTIN: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 3) {
            return false;
        }
        emitter.Testin(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), std::get<int64_t>(imms[2]));
        break;
    }
    case Opcode::DEFINEFIELDBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Definefieldbyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::DEFINEPROPERTYBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.Definepropertybyname(std::get<int64_t>(imms[0]), strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::CALLRUNTIME_NOTIFYCONCURRENTRESULT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.CallruntimeNotifyconcurrentresult();
        break;
    }
    case Opcode::DEPRECATED_LDLEXENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.DeprecatedLdlexenv();
        break;
    }
    case Opcode::WIDE_CREATEOBJECTWITHEXCLUDEDKEYS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.WideCreateobjectwithexcludedkeys(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::THROW: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.Throw();
        break;
    }
    case Opcode::CALLRUNTIME_DEFINEFIELDBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2 || imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeDefinefieldbyvalue(std::get<int64_t>(imms[0]), regs[0], regs[1]);
        break;
    }
    case Opcode::DEPRECATED_POPLEXENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.DeprecatedPoplexenv();
        break;
    }
    case Opcode::WIDE_NEWOBJRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideNewobjrange(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::THROW_NOTEXISTS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.ThrowNotexists();
        break;
    }
    case Opcode::CALLRUNTIME_DEFINEFIELDBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.CallruntimeDefinefieldbyindex(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_GETITERATORNEXT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedGetiteratornext(regs[0], regs[1]);
        break;
    }
    case Opcode::WIDE_NEWLEXENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideNewlexenv(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::THROW_PATTERNNONCOERCIBLE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.ThrowPatternnoncoercible();
        break;
    }
    case Opcode::CALLRUNTIME_TOPROPERTYKEY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.CallruntimeTopropertykey();
        break;
    }
    case Opcode::DEPRECATED_CREATEARRAYWITHBUFFER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedCreatearraywithbuffer(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::WIDE_NEWLEXENVWITHNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (literalarrays.find(ids[0]) == literalarrays.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideNewlexenvwithname(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), literalarrays.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::THROW_DELETESUPERPROPERTY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.ThrowDeletesuperproperty();
        break;
    }
    case Opcode::CALLRUNTIME_CREATEPRIVATEPROPERTY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (literalarrays.find(ids[0]) == literalarrays.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeCreateprivateproperty(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), literalarrays.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::DEPRECATED_CREATEOBJECTWITHBUFFER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedCreateobjectwithbuffer(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::WIDE_CALLRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideCallrange(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::THROW_CONSTASSIGNMENT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.ThrowConstassignment(regs[0]);
        break;
    }
    case Opcode::CALLRUNTIME_DEFINEPRIVATEPROPERTY: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 3) {
            return false;
        }
        emitter.CallruntimeDefineprivateproperty(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), std::get<int64_t>(imms[2]), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_TONUMBER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedTonumber(regs[0]);
        break;
    }
    case Opcode::WIDE_CALLTHISRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideCallthisrange(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::THROW_IFNOTOBJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.ThrowIfnotobject(regs[0]);
        break;
    }
    case Opcode::CALLRUNTIME_CALLINIT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeCallinit(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_TONUMERIC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedTonumeric(regs[0]);
        break;
    }
    case Opcode::WIDE_SUPERCALLTHISRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideSupercallthisrange(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::THROW_UNDEFINEDIFHOLE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.ThrowUndefinedifhole(regs[0], regs[1]);
        break;
    }
    case Opcode::CALLRUNTIME_DEFINESENDABLECLASS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (methods.find(ids[0]) == methods.cend())) {
            return false;
        }
        if ((ids.size() == 0) || (literalarrays.find(ids[1]) == literalarrays.cend())) {
            return false;
        }
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.CallruntimeDefinesendableclass(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), methods.find(ids[0])->second->GetIndex(method), literalarrays.find(ids[1])->second->GetIndex(method), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_NEG: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedNeg(regs[0]);
        break;
    }
    case Opcode::WIDE_SUPERCALLARROWRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideSupercallarrowrange(std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::THROW_IFSUPERNOTCORRECTCALL: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.ThrowIfsupernotcorrectcall(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_LDSENDABLECLASS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeLdsendableclass(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_NOT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedNot(regs[0]);
        break;
    }
    case Opcode::WIDE_LDOBJBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideLdobjbyindex(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_LDSENDABLEEXTERNALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeLdsendableexternalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_INC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedInc(regs[0]);
        break;
    }
    case Opcode::WIDE_STOBJBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideStobjbyindex(regs[0], std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::THROW_UNDEFINEDIFHOLEWITHNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.ThrowUndefinedifholewithname(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::CALLRUNTIME_WIDELDSENDABLEEXTERNALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeWideldsendableexternalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_DEC: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedDec(regs[0]);
        break;
    }
    case Opcode::WIDE_STOWNBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.WideStownbyindex(regs[0], std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_NEWSENDABLEENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeNewsendableenv(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_CALLARG0: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedCallarg0(regs[0]);
        break;
    }
    case Opcode::WIDE_COPYRESTARGS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideCopyrestargs(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_WIDENEWSENDABLEENV: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeWidenewsendableenv(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_CALLARG1: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedCallarg1(regs[0], regs[1]);
        break;
    }
    case Opcode::WIDE_LDLEXVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.WideLdlexvar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::CALLRUNTIME_STSENDABLEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.CallruntimeStsendablevar(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEPRECATED_CALLARGS2: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3) {
            return false;
        }
        emitter.DeprecatedCallargs2(regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::WIDE_STLEXVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.WideStlexvar(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEPRECATED_CALLARGS3: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 4) {
            return false;
        }
        emitter.DeprecatedCallargs3(regs[0], regs[1], regs[2], regs[3]);
        break;
    }
    case Opcode::WIDE_GETMODULENAMESPACE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideGetmodulenamespace(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_WIDESTSENDABLEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.CallruntimeWidestsendablevar(std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEPRECATED_CALLRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedCallrange(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::WIDE_STMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideStmodulevar(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_LDSENDABLEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.CallruntimeLdsendablevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEPRECATED_CALLSPREAD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3) {
            return false;
        }
        emitter.DeprecatedCallspread(regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::WIDE_LDLOCALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideLdlocalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_CALLTHISRANGE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedCallthisrange(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), regs[0]);
        break;
    }
    case Opcode::WIDE_LDEXTERNALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideLdexternalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_WIDELDSENDABLEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 2) {
            return false;
        }
        emitter.CallruntimeWideldsendablevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]));
        break;
    }
    case Opcode::DEPRECATED_DEFINECLASSWITHBUFFER: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (methods.find(ids[0]) == methods.cend())) {
            return false;
        }
        if (regs.size() < 2 || imms.size() < 2) {
            return false;
        }
        emitter.DeprecatedDefineclasswithbuffer(methods.find(ids[0])->second->GetIndex(method), std::get<int64_t>(imms[0]), std::get<int64_t>(imms[1]), regs[0], regs[1]);
        break;
    }
    case Opcode::WIDE_LDPATCHVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideLdpatchvar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_ISTRUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeIstrue(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_RESUMEGENERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedResumegenerator(regs[0]);
        break;
    }
    case Opcode::WIDE_STPATCHVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.WideStpatchvar(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::CALLRUNTIME_ISFALSE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeIsfalse(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_GETRESUMEMODE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedGetresumemode(regs[0]);
        break;
    }
    case Opcode::CALLRUNTIME_LDLAZYMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeLdlazymodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_GETTEMPLATEOBJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedGettemplateobject(regs[0]);
        break;
    }
    case Opcode::CALLRUNTIME_WIDELDLAZYMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeWideldlazymodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_DELOBJPROP: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedDelobjprop(regs[0], regs[1]);
        break;
    }
    case Opcode::CALLRUNTIME_LDLAZYSENDABLEMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeLdlazysendablemodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_SUSPENDGENERATOR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedSuspendgenerator(regs[0], regs[1]);
        break;
    }
    case Opcode::CALLRUNTIME_WIDELDLAZYSENDABLEMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeWideldlazysendablemodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_ASYNCFUNCTIONAWAITUNCAUGHT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedAsyncfunctionawaituncaught(regs[0], regs[1]);
        break;
    }
    case Opcode::CALLRUNTIME_SUPERCALLFORWARDALLARGS: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.CallruntimeSupercallforwardallargs(regs[0]);
        break;
    }
    case Opcode::DEPRECATED_COPYDATAPROPERTIES: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedCopydataproperties(regs[0], regs[1]);
        break;
    }
    case Opcode::CALLRUNTIME_LDSENDABLELOCALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeLdsendablelocalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_SETOBJECTWITHPROTO: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedSetobjectwithproto(regs[0], regs[1]);
        break;
    }
    case Opcode::CALLRUNTIME_WIDELDSENDABLELOCALMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.CallruntimeWideldsendablelocalmodulevar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_LDOBJBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedLdobjbyvalue(regs[0], regs[1]);
        break;
    }
    case Opcode::DEPRECATED_LDSUPERBYVALUE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedLdsuperbyvalue(regs[0], regs[1]);
        break;
    }
    case Opcode::DEPRECATED_LDOBJBYINDEX: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedLdobjbyindex(regs[0], std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_ASYNCFUNCTIONRESOLVE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3) {
            return false;
        }
        emitter.DeprecatedAsyncfunctionresolve(regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::DEPRECATED_ASYNCFUNCTIONREJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 3) {
            return false;
        }
        emitter.DeprecatedAsyncfunctionreject(regs[0], regs[1], regs[2]);
        break;
    }
    case Opcode::DEPRECATED_STLEXVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1 || imms.size() < 2) {
            return false;
        }
        emitter.DeprecatedStlexvar(std::holds_alternative<double>(imms[0]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[0]))) : std::get<int64_t>(imms[0]), std::holds_alternative<double>(imms[1]) ? bit_cast<int32_t, float>(static_cast<float>(std::get<double>(imms[1]))) : std::get<int64_t>(imms[1]), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_GETMODULENAMESPACE: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.DeprecatedGetmodulenamespace(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::DEPRECATED_STMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.DeprecatedStmodulevar(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::DEPRECATED_LDOBJBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedLdobjbyname(strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_LDSUPERBYNAME: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedLdsuperbyname(strings.find(ids[0])->second->GetIndex(method), regs[0]);
        break;
    }
    case Opcode::DEPRECATED_LDMODULEVAR: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        if (imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedLdmodulevar(strings.find(ids[0])->second->GetIndex(method), std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_STCONSTTOGLOBALRECORD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.DeprecatedStconsttoglobalrecord(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::DEPRECATED_STLETTOGLOBALRECORD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.DeprecatedStlettoglobalrecord(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::DEPRECATED_STCLASSTOGLOBALRECORD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if ((ids.size() == 0) || (strings.find(ids[0]) == strings.cend())) {
            return false;
        }
        emitter.DeprecatedStclasstoglobalrecord(strings.find(ids[0])->second->GetIndex(method));
        break;
    }
    case Opcode::DEPRECATED_LDHOMEOBJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        emitter.DeprecatedLdhomeobject();
        break;
    }
    case Opcode::DEPRECATED_CREATEOBJECTHAVINGMETHOD: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (imms.size() < 1) {
            return false;
        }
        emitter.DeprecatedCreateobjecthavingmethod(std::get<int64_t>(imms[0]));
        break;
    }
    case Opcode::DEPRECATED_DYNAMICIMPORT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 1) {
            return false;
        }
        emitter.DeprecatedDynamicimport(regs[0]);
        break;
    }
    case Opcode::DEPRECATED_ASYNCGENERATORREJECT: {
        auto ids = ins->Ids();
        auto imms = ins->Imms();
        auto regs = ins->Regs();
        if (regs.size() < 2) {
            return false;
        }
        emitter.DeprecatedAsyncgeneratorreject(regs[0], regs[1]);
        break;
    }
    default:
        assert(0);
    }

    return true;
}

}
