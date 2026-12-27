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

#include "dump_utils.h"

namespace panda::abc2program {

std::unordered_map<pandasm::Opcode, size_t> PandasmDumperUtils::opcode_literal_id_index_map_ = {
    {pandasm::Opcode::CREATEARRAYWITHBUFFER, 0},
    {pandasm::Opcode::CREATEOBJECTWITHBUFFER, 0},
    {pandasm::Opcode::DEFINECLASSWITHBUFFER, 1},
    {pandasm::Opcode::NEWLEXENVWITHNAME, 0},
    {pandasm::Opcode::WIDE_NEWLEXENVWITHNAME, 0},
    {pandasm::Opcode::CALLRUNTIME_CREATEPRIVATEPROPERTY, 0},
    {pandasm::Opcode::CALLRUNTIME_DEFINESENDABLECLASS, 1},
};

} // namespace panda::abc2program
