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

#include "assembly-parser.h"
#include "utils/number-utils.h"

namespace panda::pandasm {
bool Parser::ParseOperands()
{
    std::string_view p;
    uint64_t number;
    LOG(DEBUG, ASSEMBLER) << "operand search started (line " << line_stric_ << "): " << context_.tokens[0].whole_line;
    switch(context_.WaitFor())
    {
            case Token::Type::ID_OP_LDUNDEFINED: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDNULL: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDTRUE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDFALSE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEEMPTYOBJECT: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEEMPTYARRAY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEARRAYWITHBUFFER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEOBJECTWITHBUFFER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NEWOBJRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NEWLEXENV: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ADD2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SUB2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_MUL2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DIV2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_MOD2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_EQ: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NOTEQ: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LESS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LESSEQ: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GREATER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GREATEREQ: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SHL2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SHR2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASHR2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_AND2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_OR2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_XOR2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_EXP: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_TYPEOF: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_TONUMBER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_TONUMERIC: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NEG: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NOT: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_INC: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEC: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ISTRUE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ISFALSE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ISIN: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_INSTANCEOF: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STRICTNOTEQ: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STRICTEQ: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLARG0: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLARG1: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLARGS2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLARGS3: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLTHIS0: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLTHIS1: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLTHIS2: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLTHIS3: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLTHISRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SUPERCALLTHISRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEFINEFUNC: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandCall();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEFINEMETHOD: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandCall();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEFINECLASSWITHBUFFER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETNEXTPROPNAME: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDOBJBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOBJBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDSUPERBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDOBJBYINDEX: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOBJBYINDEX: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDLEXVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STLEXVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDA_STR: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_TRYLDGLOBALBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_TRYSTGLOBALBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDGLOBALVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDOBJBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOBJBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_MOV: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDSUPERBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STCONSTTOGLOBALRECORD: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STTOGLOBALRECORD: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDTHISBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STTHISBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDTHISBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STTHISBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JMP: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JEQZ: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNEZ: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JSTRICTEQZ: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNSTRICTEQZ: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JEQNULL: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNENULL: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JSTRICTEQNULL: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNSTRICTEQNULL: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JEQUNDEFINED: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNEUNDEFINED: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JSTRICTEQUNDEFINED: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNSTRICTEQUNDEFINED: {
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JEQ: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JSTRICTEQ: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_JNSTRICTEQ: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLabel();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDA: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STA: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDAI: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_FLDAI: {
                if (!context_.Mask()) {
                ParseOperandFloat(true);
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_RETURN: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_RETURNUNDEFINED: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETPROPITERATOR: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETITERATOR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CLOSEITERATOR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_POPLEXENV: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDNAN: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDINFINITY: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETUNMAPPEDARGS: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDGLOBAL: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDNEWTARGET: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDTHIS: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDHOLE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEREGEXPWITHLITERAL: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETTEMPLATEOBJECT: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SETOBJECTWITHPROTO: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOWNBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOWNBYINDEX: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOWNBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETMODULENAMESPACE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDLOCALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDEXTERNALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STGLOBALVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOWNBYNAMEWITHNAMESET: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASYNCGENERATORREJECT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STOWNBYVALUEWITHNAMESET: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDSYMBOL: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASYNCFUNCTIONENTER: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDFUNCTION: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEBUGGER: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEGENERATOROBJ: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEITERRESULTOBJ: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEOBJECTWITHEXCLUDEDKEYS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NEWOBJAPPLY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NEWLEXENVWITHNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CREATEASYNCGENERATOROBJ: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASYNCGENERATORRESOLVE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SUPERCALLSPREAD: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_APPLY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SUPERCALLARROWRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEFINEGETTERSETTERBYVALUE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DYNAMICIMPORT: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_RESUMEGENERATOR: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETRESUMEMODE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DELOBJPROP: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SUSPENDGENERATOR: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASYNCFUNCTIONAWAITUNCAUGHT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_COPYDATAPROPERTIES: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STARRAYSPREAD: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STSUPERBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASYNCFUNCTIONRESOLVE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_ASYNCFUNCTIONREJECT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_COPYRESTARGS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STSUPERBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDBIGINT: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_NOP: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_SETGENERATORSTATE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_GETASYNCITERATOR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_LDPRIVATEPROPERTY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_STPRIVATEPROPERTY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_TESTIN: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEFINEFIELDBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEFINEPROPERTYBYNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_NOTIFYCONCURRENTRESULT: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDLEXENV: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_CREATEOBJECTWITHEXCLUDEDKEYS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_DEFINEFIELDBYVALUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_POPLEXENV: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_NEWOBJRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_NOTEXISTS: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_DEFINEFIELDBYINDEX: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_GETITERATORNEXT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_NEWLEXENV: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_PATTERNNONCOERCIBLE: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_TOPROPERTYKEY: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CREATEARRAYWITHBUFFER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_NEWLEXENVWITHNAME: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_DELETESUPERPROPERTY: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_CREATEPRIVATEPROPERTY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CREATEOBJECTWITHBUFFER: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_CALLRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_CONSTASSIGNMENT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_DEFINEPRIVATEPROPERTY: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_TONUMBER: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_CALLTHISRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_IFNOTOBJECT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_CALLINIT: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_TONUMERIC: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_SUPERCALLTHISRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_UNDEFINEDIFHOLE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_DEFINESENDABLECLASS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandLiteralArray();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_NEG: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_SUPERCALLARROWRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_IFSUPERNOTCORRECTCALL: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_LDSENDABLECLASS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_NOT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_LDOBJBYINDEX: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_LDSENDABLEEXTERNALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_INC: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_STOBJBYINDEX: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_THROW_UNDEFINEDIFHOLEWITHNAME: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDELDSENDABLEEXTERNALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_DEC: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_STOWNBYINDEX: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_NEWSENDABLEENV: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLARG0: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_COPYRESTARGS: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDENEWSENDABLEENV: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLARG1: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_LDLEXVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_STSENDABLEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLARGS2: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_STLEXVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLARGS3: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_GETMODULENAMESPACE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDESTSENDABLEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_STMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_LDSENDABLEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLSPREAD: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_LDLOCALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CALLTHISRANGE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_LDEXTERNALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDELDSENDABLEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_DEFINECLASSWITHBUFFER: {
                if (!context_.Mask()) {
                ParseOperandCall();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_LDPATCHVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_ISTRUE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_RESUMEGENERATOR: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_WIDE_STPATCHVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_ISFALSE: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_GETRESUMEMODE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_LDLAZYMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_GETTEMPLATEOBJECT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDELDLAZYMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_DELOBJPROP: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_LDLAZYSENDABLEMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_SUSPENDGENERATOR: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDELDLAZYSENDABLEMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_ASYNCFUNCTIONAWAITUNCAUGHT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_SUPERCALLFORWARDALLARGS: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_COPYDATAPROPERTIES: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_LDSENDABLELOCALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_SETOBJECTWITHPROTO: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_CALLRUNTIME_WIDELDSENDABLELOCALMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDOBJBYVALUE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDSUPERBYVALUE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDOBJBYINDEX: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_ASYNCFUNCTIONRESOLVE: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_ASYNCFUNCTIONREJECT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_STLEXVAR: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_GETMODULENAMESPACE: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_STMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDOBJBYNAME: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDSUPERBYNAME: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDMODULEVAR: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_STCONSTTOGLOBALRECORD: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_STLETTOGLOBALRECORD: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_STCLASSTOGLOBALRECORD: {
                if (!context_.Mask()) {
                ParseOperandString();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_LDHOMEOBJECT: {
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_CREATEOBJECTHAVINGMETHOD: {
                if (!context_.Mask()) {
                ParseOperandInteger();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_DYNAMICIMPORT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
            case Token::Type::ID_OP_DEPRECATED_ASYNCGENERATORREJECT: {
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {
                    ParseOperandComma();
                } else {
                    context_.err = GetError("Expected comma.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                if (!context_.Mask()) {

                if (RegValidName()) {
                    p = context_.GiveToken();
                    p.remove_prefix(1);
                    number = ToNumber(p);
                    size_t reg_width = panda::pandasm::INST_WIDTH_TABLE[static_cast<size_t>(opcode_)];
                    if ((1ull << reg_width) <= number) {
                        context_.err = GetError("Register width mismatch.", Error::ErrorType::ERR_BAD_OPERAND);
                    }
                } else if (context_.err.err == Error::ErrorType::ERR_NONE) {
                    context_.err = GetError("Invalid name of register.", Error::ErrorType::ERR_BAD_NAME_REG);
                }

                ParseOperandVreg();
                } else {
                    context_.err = GetError("Expected more arguments.", Error::ErrorType::ERR_BAD_NUMBER_OPERANDS);
                }
                ParseOperandNone();
            } break;
        default:
            context_.err = GetError("No such operation.", Error::ErrorType::ERR_BAD_NONEXISTING_OPERATION);
            return false;
    }
    return context_.Mask();
}
}
