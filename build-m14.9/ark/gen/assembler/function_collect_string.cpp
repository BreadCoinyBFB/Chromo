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

#include "assembly-function.h"
#include "assembly-ins.h"

namespace panda::pandasm {

std::set<std::string> panda::pandasm::Function::CollectStringsFromFunctionInsns() const {
    std::set<std::string> function_strings {};
    for (const auto &panda_insn : this->ins) {
        switch (panda_insn->opcode) {
            case Opcode::DEFINEFUNC: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEFINEMETHOD: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEFINECLASSWITHBUFFER: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::LDA_STR: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::TRYLDGLOBALBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::TRYSTGLOBALBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::LDGLOBALVAR: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::LDOBJBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STOBJBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::LDSUPERBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STCONSTTOGLOBALRECORD: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STTOGLOBALRECORD: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::LDTHISBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STTHISBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::CREATEREGEXPWITHLITERAL: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STOWNBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STGLOBALVAR: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STOWNBYNAMEWITHNAMESET: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::STSUPERBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::LDBIGINT: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEFINEFIELDBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEFINEPROPERTYBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::CALLRUNTIME_DEFINESENDABLECLASS: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::THROW_UNDEFINEDIFHOLEWITHNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_DEFINECLASSWITHBUFFER: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_GETMODULENAMESPACE: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_STMODULEVAR: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_LDOBJBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_LDSUPERBYNAME: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_LDMODULEVAR: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_STCONSTTOGLOBALRECORD: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_STLETTOGLOBALRECORD: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            case Opcode::DEPRECATED_STCLASSTOGLOBALRECORD: {
                function_strings.insert(panda_insn->Ids()[0]);
                break;
            }
            default:
                break;
        }
    }
    return function_strings;
}

} // namespace panda::pandasm
