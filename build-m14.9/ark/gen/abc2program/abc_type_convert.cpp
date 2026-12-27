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

#include "common/abc_type_converter.h"
#include "proto_data_accessor-inl.h"

namespace panda::abc2program {

pandasm::Type AbcTypeConverter::PandaFileTypeToPandasmType(const panda_file::Type& type,
                                                           panda_file::ProtoDataAccessor& pda,
                                                           size_t& ref_idx) const {
    pandasm::Type pandasm_type;

    switch (type.GetId()) {
    case panda_file::Type::TypeId::INVALID:
        pandasm_type = pandasm::Type("invalid", 0);
        break;
    case panda_file::Type::TypeId::VOID:
        pandasm_type = pandasm::Type("void", 0);
        break;
    case panda_file::Type::TypeId::U1:
        pandasm_type = pandasm::Type("u1", 0);
        break;
    case panda_file::Type::TypeId::I8:
        pandasm_type = pandasm::Type("i8", 0);
        break;
    case panda_file::Type::TypeId::U8:
        pandasm_type = pandasm::Type("u8", 0);
        break;
    case panda_file::Type::TypeId::I16:
        pandasm_type = pandasm::Type("i16", 0);
        break;
    case panda_file::Type::TypeId::U16:
        pandasm_type = pandasm::Type("u16", 0);
        break;
    case panda_file::Type::TypeId::I32:
        pandasm_type = pandasm::Type("i32", 0);
        break;
    case panda_file::Type::TypeId::U32:
        pandasm_type = pandasm::Type("u32", 0);
        break;
    case panda_file::Type::TypeId::F32:
        pandasm_type = pandasm::Type("f32", 0);
        break;
    case panda_file::Type::TypeId::F64:
        pandasm_type = pandasm::Type("f64", 0);
        break;
    case panda_file::Type::TypeId::I64:
        pandasm_type = pandasm::Type("i64", 0);
        break;
    case panda_file::Type::TypeId::U64:
        pandasm_type = pandasm::Type("u64", 0);
        break;
    case panda_file::Type::TypeId::REFERENCE:
        pandasm_type = pandasm::Type::FromDescriptor(entity_container_.GetStringById(pda.GetReferenceType(ref_idx++)));
        break;
    case panda_file::Type::TypeId::TAGGED:
        pandasm_type = pandasm::Type("any", 0);
        break;
    }

    return pandasm_type;
}

pandasm::Type AbcTypeConverter::FieldTypeToPandasmType(const uint32_t& type) const {
    pandasm::Type field_type;

    auto pf_type = panda_file::Type::GetTypeFromFieldEncoding(type);

    switch (pf_type.GetId()) {
    case panda_file::Type::TypeId::INVALID:
        field_type = pandasm::Type("invalid", 0);
        break;
    case panda_file::Type::TypeId::VOID:
        field_type = pandasm::Type("void", 0);
        break;
    case panda_file::Type::TypeId::U1:
        field_type = pandasm::Type("u1", 0);
        break;
    case panda_file::Type::TypeId::I8:
        field_type = pandasm::Type("i8", 0);
        break;
    case panda_file::Type::TypeId::U8:
        field_type = pandasm::Type("u8", 0);
        break;
    case panda_file::Type::TypeId::I16:
        field_type = pandasm::Type("i16", 0);
        break;
    case panda_file::Type::TypeId::U16:
        field_type = pandasm::Type("u16", 0);
        break;
    case panda_file::Type::TypeId::I32:
        field_type = pandasm::Type("i32", 0);
        break;
    case panda_file::Type::TypeId::U32:
        field_type = pandasm::Type("u32", 0);
        break;
    case panda_file::Type::TypeId::F32:
        field_type = pandasm::Type("f32", 0);
        break;
    case panda_file::Type::TypeId::F64:
        field_type = pandasm::Type("f64", 0);
        break;
    case panda_file::Type::TypeId::I64:
        field_type = pandasm::Type("i64", 0);
        break;
    case panda_file::Type::TypeId::U64:
        field_type = pandasm::Type("u64", 0);
        break;
    case panda_file::Type::TypeId::TAGGED:
        field_type = pandasm::Type("any", 0);
        break;
    default:
        panda_file::File::EntityId field_id(type);
        std::string type_name = entity_container_.GetStringById(field_id);

        field_type = pandasm::Type::FromDescriptor(type_name);
        break;
    }

    return field_type;
}

} // namespace panda::abc2program