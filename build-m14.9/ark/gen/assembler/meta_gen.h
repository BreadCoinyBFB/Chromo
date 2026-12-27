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


std::optional<Metadata::Error>
RecordMetadata::Validate(const std::string_view &attribute) const {
    if (attribute == "external") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'external' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
RecordMetadata::Validate([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) const {
    if (attribute == "external") {
        return Error("Attribute 'external' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
FieldMetadata::Validate(const std::string_view &attribute) const {
    if (attribute == "external") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'external' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "static") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'static' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "volatile") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'volatile' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "value") {
        return Error("Attribute 'value' must have a value",
                     Error::Type::MISSING_VALUE);
    }

    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
FieldMetadata::Validate(const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) const {
    if (attribute == "value") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'value' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "external") {
        return Error("Attribute 'external' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "static") {
        return Error("Attribute 'static' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "volatile") {
        return Error("Attribute 'volatile' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
FunctionMetadata::Validate(const std::string_view &attribute) const {
    if (attribute == "external") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'external' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "native") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'native' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "noimpl") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'noimpl' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "static") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'static' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "ctor") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'ctor' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    if (attribute == "cctor") {
        if (HasAttribute(attribute)) {
            return Error("Attribute 'cctor' already defined",
                         Error::Type::MULTIPLE_ATTRIBUTE);
        }
        return {};
    }

    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
FunctionMetadata::Validate([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) const {
    if (attribute == "external") {
        return Error("Attribute 'external' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "native") {
        return Error("Attribute 'native' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "noimpl") {
        return Error("Attribute 'noimpl' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "static") {
        return Error("Attribute 'static' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "ctor") {
        return Error("Attribute 'ctor' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    if (attribute == "cctor") {
        return Error("Attribute 'cctor' must not have a value",
                     Error::Type::UNEXPECTED_VALUE);
    }

    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
ParamMetadata::Validate([[maybe_unused]] const std::string_view &attribute) const {
    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

std::optional<Metadata::Error>
ParamMetadata::Validate([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) const {
    return Error(std::string("Unknown attribute '").append(attribute) + "'",
                 Error::Type::UNKNOWN_ATTRIBUTE);
}

void RecordMetadata::SetFlags([[maybe_unused]] const std::string_view &attribute) {

}

void RecordMetadata::SetFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void RecordMetadata::RemoveFlags([[maybe_unused]] const std::string_view &attribute) {

}

void RecordMetadata::RemoveFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void FieldMetadata::SetFlags(const std::string_view &attribute) {
    if (attribute == "static") {
        SetAccessFlags(GetAccessFlags() | ACC_STATIC);
    }
    if (attribute == "volatile") {
        SetAccessFlags(GetAccessFlags() | ACC_VOLATILE);
    }
}

void FieldMetadata::SetFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void FieldMetadata::RemoveFlags(const std::string_view &attribute) {
    if (attribute == "static") {
        if ((GetAccessFlags() & ACC_STATIC) != 0) {
            SetAccessFlags(GetAccessFlags() ^ (ACC_STATIC));
        }
    }
    if (attribute == "volatile") {
        if ((GetAccessFlags() & ACC_VOLATILE) != 0) {
            SetAccessFlags(GetAccessFlags() ^ (ACC_VOLATILE));
        }
    }
}

void FieldMetadata::RemoveFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void FunctionMetadata::SetFlags(const std::string_view &attribute) {
    if (attribute == "native") {
        SetAccessFlags(GetAccessFlags() | ACC_NATIVE);
    }
    if (attribute == "noimpl") {
        SetAccessFlags(GetAccessFlags() | ACC_ABSTRACT);
    }
    if (attribute == "static") {
        SetAccessFlags(GetAccessFlags() | ACC_STATIC);
    }
}

void FunctionMetadata::SetFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void FunctionMetadata::RemoveFlags(const std::string_view &attribute) {
    if (attribute == "native") {
        if ((GetAccessFlags() & ACC_NATIVE) != 0) {
            SetAccessFlags(GetAccessFlags() ^ (ACC_NATIVE));
        }
    }
    if (attribute == "noimpl") {
        if ((GetAccessFlags() & ACC_ABSTRACT) != 0) {
            SetAccessFlags(GetAccessFlags() ^ (ACC_ABSTRACT));
        }
    }
    if (attribute == "static") {
        if ((GetAccessFlags() & ACC_STATIC) != 0) {
            SetAccessFlags(GetAccessFlags() ^ (ACC_STATIC));
        }
    }
}

void FunctionMetadata::RemoveFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void ParamMetadata::SetFlags([[maybe_unused]] const std::string_view &attribute) {

}

void ParamMetadata::SetFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

void ParamMetadata::RemoveFlags([[maybe_unused]] const std::string_view &attribute) {

}

void ParamMetadata::RemoveFlags([[maybe_unused]] const std::string_view &attribute, [[maybe_unused]] const std::string_view &value) {

}

