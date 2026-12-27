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

#include <iostream>
#include "assembly-ins.h"

namespace panda::pandasm {

std::string panda::pandasm::Ins::ToString(std::string endline, bool print_args /* = false */,
                                          size_t first_arg_idx /* = 0*/) const {
    std::string full_operation = "";
    std::string reg_case = "";
    if (this->IsLabel()) {
        full_operation += static_cast<const LabelIns *>(this)->Label() +": ";
    }
    switch(this->opcode) {

        case panda::pandasm::Opcode::LDUNDEFINED: {
            full_operation += "ldundefined";
        } break;
        case panda::pandasm::Opcode::LDNULL: {
            full_operation += "ldnull";
        } break;
        case panda::pandasm::Opcode::LDTRUE: {
            full_operation += "ldtrue";
        } break;
        case panda::pandasm::Opcode::LDFALSE: {
            full_operation += "ldfalse";
        } break;
        case panda::pandasm::Opcode::CREATEEMPTYOBJECT: {
            full_operation += "createemptyobject";
        } break;
        case panda::pandasm::Opcode::CREATEEMPTYARRAY: {
            full_operation += "createemptyarray";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CREATEARRAYWITHBUFFER: {
            full_operation += "createarraywithbuffer";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::CREATEOBJECTWITHBUFFER: {
            full_operation += "createobjectwithbuffer";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::NEWOBJRANGE: {
            full_operation += "newobjrange";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::NEWLEXENV: {
            full_operation += "newlexenv";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::ADD2: {
            full_operation += "add2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SUB2: {
            full_operation += "sub2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::MUL2: {
            full_operation += "mul2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DIV2: {
            full_operation += "div2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::MOD2: {
            full_operation += "mod2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::EQ: {
            full_operation += "eq";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::NOTEQ: {
            full_operation += "noteq";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LESS: {
            full_operation += "less";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LESSEQ: {
            full_operation += "lesseq";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::GREATER: {
            full_operation += "greater";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::GREATEREQ: {
            full_operation += "greatereq";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SHL2: {
            full_operation += "shl2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SHR2: {
            full_operation += "shr2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::ASHR2: {
            full_operation += "ashr2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::AND2: {
            full_operation += "and2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::OR2: {
            full_operation += "or2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::XOR2: {
            full_operation += "xor2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::EXP: {
            full_operation += "exp";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::TYPEOF: {
            full_operation += "typeof";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::TONUMBER: {
            full_operation += "tonumber";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::TONUMERIC: {
            full_operation += "tonumeric";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::NEG: {
            full_operation += "neg";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::NOT: {
            full_operation += "not";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::INC: {
            full_operation += "inc";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEC: {
            full_operation += "dec";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::ISTRUE: {
            full_operation += "istrue";
        } break;
        case panda::pandasm::Opcode::ISFALSE: {
            full_operation += "isfalse";
        } break;
        case panda::pandasm::Opcode::ISIN: {
            full_operation += "isin";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::INSTANCEOF: {
            full_operation += "instanceof";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STRICTNOTEQ: {
            full_operation += "strictnoteq";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STRICTEQ: {
            full_operation += "stricteq";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLARG0: {
            full_operation += "callarg0";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLARG1: {
            full_operation += "callarg1";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLARGS2: {
            full_operation += "callargs2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLARGS3: {
            full_operation += "callargs3";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLTHIS0: {
            full_operation += "callthis0";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLTHIS1: {
            full_operation += "callthis1";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLTHIS2: {
            full_operation += "callthis2";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLTHIS3: {
            full_operation += "callthis3";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
            full_operation += RegToString(3, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLTHISRANGE: {
            full_operation += "callthisrange";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SUPERCALLTHISRANGE: {
            full_operation += "supercallthisrange";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEFINEFUNC: {
            full_operation += "definefunc";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEFINEMETHOD: {
            full_operation += "definemethod";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEFINECLASSWITHBUFFER: {
            full_operation += "defineclasswithbuffer";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += IdToString(1, false);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::GETNEXTPROPNAME: {
            full_operation += "getnextpropname";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDOBJBYVALUE: {
            full_operation += "ldobjbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STOBJBYVALUE: {
            full_operation += "stobjbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDSUPERBYVALUE: {
            full_operation += "ldsuperbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDOBJBYINDEX: {
            full_operation += "ldobjbyindex";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::STOBJBYINDEX: {
            full_operation += "stobjbyindex";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::LDLEXVAR: {
            full_operation += "ldlexvar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::STLEXVAR: {
            full_operation += "stlexvar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::LDA_STR: {
            full_operation += "lda.str";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::TRYLDGLOBALBYNAME: {
            full_operation += "tryldglobalbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::TRYSTGLOBALBYNAME: {
            full_operation += "trystglobalbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::LDGLOBALVAR: {
            full_operation += "ldglobalvar";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::LDOBJBYNAME: {
            full_operation += "ldobjbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::STOBJBYNAME: {
            full_operation += "stobjbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::MOV: {
            full_operation += "mov";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDSUPERBYNAME: {
            full_operation += "ldsuperbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::STCONSTTOGLOBALRECORD: {
            full_operation += "stconsttoglobalrecord";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::STTOGLOBALRECORD: {
            full_operation += "sttoglobalrecord";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::LDTHISBYNAME: {
            full_operation += "ldthisbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::STTHISBYNAME: {
            full_operation += "stthisbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::LDTHISBYVALUE: {
            full_operation += "ldthisbyvalue";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::STTHISBYVALUE: {
            full_operation += "stthisbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::JMP: {
            full_operation += "jmp";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JEQZ: {
            full_operation += "jeqz";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JNEZ: {
            full_operation += "jnez";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JSTRICTEQZ: {
            full_operation += "jstricteqz";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JNSTRICTEQZ: {
            full_operation += "jnstricteqz";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JEQNULL: {
            full_operation += "jeqnull";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JNENULL: {
            full_operation += "jnenull";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JSTRICTEQNULL: {
            full_operation += "jstricteqnull";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JNSTRICTEQNULL: {
            full_operation += "jnstricteqnull";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JEQUNDEFINED: {
            full_operation += "jequndefined";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JNEUNDEFINED: {
            full_operation += "jneundefined";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JSTRICTEQUNDEFINED: {
            full_operation += "jstrictequndefined";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JNSTRICTEQUNDEFINED: {
            full_operation += "jnstrictequndefined";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::JEQ: {
            full_operation += "jeq";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::JNE: {
            full_operation += "jne";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::JSTRICTEQ: {
            full_operation += "jstricteq";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::JNSTRICTEQ: {
            full_operation += "jnstricteq";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::LDA: {
            full_operation += "lda";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STA: {
            full_operation += "sta";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDAI: {
            full_operation += "ldai";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::FLDAI: {
            full_operation += "fldai";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::RETURN: {
            full_operation += "return";
        } break;
        case panda::pandasm::Opcode::RETURNUNDEFINED: {
            full_operation += "returnundefined";
        } break;
        case panda::pandasm::Opcode::GETPROPITERATOR: {
            full_operation += "getpropiterator";
        } break;
        case panda::pandasm::Opcode::GETITERATOR: {
            full_operation += "getiterator";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CLOSEITERATOR: {
            full_operation += "closeiterator";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::POPLEXENV: {
            full_operation += "poplexenv";
        } break;
        case panda::pandasm::Opcode::LDNAN: {
            full_operation += "ldnan";
        } break;
        case panda::pandasm::Opcode::LDINFINITY: {
            full_operation += "ldinfinity";
        } break;
        case panda::pandasm::Opcode::GETUNMAPPEDARGS: {
            full_operation += "getunmappedargs";
        } break;
        case panda::pandasm::Opcode::LDGLOBAL: {
            full_operation += "ldglobal";
        } break;
        case panda::pandasm::Opcode::LDNEWTARGET: {
            full_operation += "ldnewtarget";
        } break;
        case panda::pandasm::Opcode::LDTHIS: {
            full_operation += "ldthis";
        } break;
        case panda::pandasm::Opcode::LDHOLE: {
            full_operation += "ldhole";
        } break;
        case panda::pandasm::Opcode::CREATEREGEXPWITHLITERAL: {
            full_operation += "createregexpwithliteral";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::CALLRANGE: {
            full_operation += "callrange";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::GETTEMPLATEOBJECT: {
            full_operation += "gettemplateobject";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::SETOBJECTWITHPROTO: {
            full_operation += "setobjectwithproto";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STOWNBYVALUE: {
            full_operation += "stownbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STOWNBYINDEX: {
            full_operation += "stownbyindex";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::STOWNBYNAME: {
            full_operation += "stownbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::GETMODULENAMESPACE: {
            full_operation += "getmodulenamespace";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::STMODULEVAR: {
            full_operation += "stmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::LDLOCALMODULEVAR: {
            full_operation += "ldlocalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::LDEXTERNALMODULEVAR: {
            full_operation += "ldexternalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::STGLOBALVAR: {
            full_operation += "stglobalvar";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::STOWNBYNAMEWITHNAMESET: {
            full_operation += "stownbynamewithnameset";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::ASYNCGENERATORREJECT: {
            full_operation += "asyncgeneratorreject";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STOWNBYVALUEWITHNAMESET: {
            full_operation += "stownbyvaluewithnameset";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDSYMBOL: {
            full_operation += "ldsymbol";
        } break;
        case panda::pandasm::Opcode::ASYNCFUNCTIONENTER: {
            full_operation += "asyncfunctionenter";
        } break;
        case panda::pandasm::Opcode::LDFUNCTION: {
            full_operation += "ldfunction";
        } break;
        case panda::pandasm::Opcode::DEBUGGER: {
            full_operation += "debugger";
        } break;
        case panda::pandasm::Opcode::CREATEGENERATOROBJ: {
            full_operation += "creategeneratorobj";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CREATEITERRESULTOBJ: {
            full_operation += "createiterresultobj";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CREATEOBJECTWITHEXCLUDEDKEYS: {
            full_operation += "createobjectwithexcludedkeys";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::NEWOBJAPPLY: {
            full_operation += "newobjapply";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::NEWLEXENVWITHNAME: {
            full_operation += "newlexenvwithname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::CREATEASYNCGENERATOROBJ: {
            full_operation += "createasyncgeneratorobj";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::ASYNCGENERATORRESOLVE: {
            full_operation += "asyncgeneratorresolve";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SUPERCALLSPREAD: {
            full_operation += "supercallspread";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::APPLY: {
            full_operation += "apply";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SUPERCALLARROWRANGE: {
            full_operation += "supercallarrowrange";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEFINEGETTERSETTERBYVALUE: {
            full_operation += "definegettersetterbyvalue";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
            full_operation += RegToString(3, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DYNAMICIMPORT: {
            full_operation += "dynamicimport";
        } break;
        case panda::pandasm::Opcode::RESUMEGENERATOR: {
            full_operation += "resumegenerator";
        } break;
        case panda::pandasm::Opcode::GETRESUMEMODE: {
            full_operation += "getresumemode";
        } break;
        case panda::pandasm::Opcode::DELOBJPROP: {
            full_operation += "delobjprop";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::SUSPENDGENERATOR: {
            full_operation += "suspendgenerator";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::ASYNCFUNCTIONAWAITUNCAUGHT: {
            full_operation += "asyncfunctionawaituncaught";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::COPYDATAPROPERTIES: {
            full_operation += "copydataproperties";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STARRAYSPREAD: {
            full_operation += "starrayspread";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STSUPERBYVALUE: {
            full_operation += "stsuperbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::ASYNCFUNCTIONRESOLVE: {
            full_operation += "asyncfunctionresolve";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::ASYNCFUNCTIONREJECT: {
            full_operation += "asyncfunctionreject";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::COPYRESTARGS: {
            full_operation += "copyrestargs";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::STSUPERBYNAME: {
            full_operation += "stsuperbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDBIGINT: {
            full_operation += "ldbigint";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::NOP: {
            full_operation += "nop";
        } break;
        case panda::pandasm::Opcode::SETGENERATORSTATE: {
            full_operation += "setgeneratorstate";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::GETASYNCITERATOR: {
            full_operation += "getasynciterator";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::LDPRIVATEPROPERTY: {
            full_operation += "ldprivateproperty";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += ImmToString(2, false);
        } break;
        case panda::pandasm::Opcode::STPRIVATEPROPERTY: {
            full_operation += "stprivateproperty";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += ImmToString(2, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::TESTIN: {
            full_operation += "testin";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += ImmToString(2, false);
        } break;
        case panda::pandasm::Opcode::DEFINEFIELDBYNAME: {
            full_operation += "definefieldbyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEFINEPROPERTYBYNAME: {
            full_operation += "definepropertybyname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_NOTIFYCONCURRENTRESULT: {
            full_operation += "callruntime.notifyconcurrentresult";
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDLEXENV: {
            full_operation += "deprecated.ldlexenv";
        } break;
        case panda::pandasm::Opcode::WIDE_CREATEOBJECTWITHEXCLUDEDKEYS: {
            full_operation += "wide.createobjectwithexcludedkeys";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::THROW: {
            full_operation += "throw";
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_DEFINEFIELDBYVALUE: {
            full_operation += "callruntime.definefieldbyvalue";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_POPLEXENV: {
            full_operation += "deprecated.poplexenv";
        } break;
        case panda::pandasm::Opcode::WIDE_NEWOBJRANGE: {
            full_operation += "wide.newobjrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::THROW_NOTEXISTS: {
            full_operation += "throw.notexists";
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_DEFINEFIELDBYINDEX: {
            full_operation += "callruntime.definefieldbyindex";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_GETITERATORNEXT: {
            full_operation += "deprecated.getiteratornext";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_NEWLEXENV: {
            full_operation += "wide.newlexenv";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::THROW_PATTERNNONCOERCIBLE: {
            full_operation += "throw.patternnoncoercible";
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_TOPROPERTYKEY: {
            full_operation += "callruntime.topropertykey";
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CREATEARRAYWITHBUFFER: {
            full_operation += "deprecated.createarraywithbuffer";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::WIDE_NEWLEXENVWITHNAME: {
            full_operation += "wide.newlexenvwithname";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::THROW_DELETESUPERPROPERTY: {
            full_operation += "throw.deletesuperproperty";
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_CREATEPRIVATEPROPERTY: {
            full_operation += "callruntime.createprivateproperty";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CREATEOBJECTWITHBUFFER: {
            full_operation += "deprecated.createobjectwithbuffer";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::WIDE_CALLRANGE: {
            full_operation += "wide.callrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::THROW_CONSTASSIGNMENT: {
            full_operation += "throw.constassignment";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_DEFINEPRIVATEPROPERTY: {
            full_operation += "callruntime.defineprivateproperty";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += ImmToString(2, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_TONUMBER: {
            full_operation += "deprecated.tonumber";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_CALLTHISRANGE: {
            full_operation += "wide.callthisrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::THROW_IFNOTOBJECT: {
            full_operation += "throw.ifnotobject";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_CALLINIT: {
            full_operation += "callruntime.callinit";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_TONUMERIC: {
            full_operation += "deprecated.tonumeric";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_SUPERCALLTHISRANGE: {
            full_operation += "wide.supercallthisrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::THROW_UNDEFINEDIFHOLE: {
            full_operation += "throw.undefinedifhole";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_DEFINESENDABLECLASS: {
            full_operation += "callruntime.definesendableclass";
            full_operation += ImmToString(0, true);
            full_operation += IdToString(0, false);
            full_operation += IdToString(1, false);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_NEG: {
            full_operation += "deprecated.neg";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_SUPERCALLARROWRANGE: {
            full_operation += "wide.supercallarrowrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::THROW_IFSUPERNOTCORRECTCALL: {
            full_operation += "throw.ifsupernotcorrectcall";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_LDSENDABLECLASS: {
            full_operation += "callruntime.ldsendableclass";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_NOT: {
            full_operation += "deprecated.not";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_LDOBJBYINDEX: {
            full_operation += "wide.ldobjbyindex";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_LDSENDABLEEXTERNALMODULEVAR: {
            full_operation += "callruntime.ldsendableexternalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_INC: {
            full_operation += "deprecated.inc";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_STOBJBYINDEX: {
            full_operation += "wide.stobjbyindex";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += ImmToString(0, false);
        } break;
        case panda::pandasm::Opcode::THROW_UNDEFINEDIFHOLEWITHNAME: {
            full_operation += "throw.undefinedifholewithname";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDELDSENDABLEEXTERNALMODULEVAR: {
            full_operation += "callruntime.wideldsendableexternalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_DEC: {
            full_operation += "deprecated.dec";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_STOWNBYINDEX: {
            full_operation += "wide.stownbyindex";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += ImmToString(0, false);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_NEWSENDABLEENV: {
            full_operation += "callruntime.newsendableenv";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLARG0: {
            full_operation += "deprecated.callarg0";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_COPYRESTARGS: {
            full_operation += "wide.copyrestargs";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDENEWSENDABLEENV: {
            full_operation += "callruntime.widenewsendableenv";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLARG1: {
            full_operation += "deprecated.callarg1";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_LDLEXVAR: {
            full_operation += "wide.ldlexvar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_STSENDABLEVAR: {
            full_operation += "callruntime.stsendablevar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLARGS2: {
            full_operation += "deprecated.callargs2";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_STLEXVAR: {
            full_operation += "wide.stlexvar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLARGS3: {
            full_operation += "deprecated.callargs3";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
            full_operation += RegToString(3, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_GETMODULENAMESPACE: {
            full_operation += "wide.getmodulenamespace";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDESTSENDABLEVAR: {
            full_operation += "callruntime.widestsendablevar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLRANGE: {
            full_operation += "deprecated.callrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_STMODULEVAR: {
            full_operation += "wide.stmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_LDSENDABLEVAR: {
            full_operation += "callruntime.ldsendablevar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLSPREAD: {
            full_operation += "deprecated.callspread";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_LDLOCALMODULEVAR: {
            full_operation += "wide.ldlocalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CALLTHISRANGE: {
            full_operation += "deprecated.callthisrange";
            full_operation += ImmToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_LDEXTERNALMODULEVAR: {
            full_operation += "wide.ldexternalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDELDSENDABLEVAR: {
            full_operation += "callruntime.wideldsendablevar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_DEFINECLASSWITHBUFFER: {
            full_operation += "deprecated.defineclasswithbuffer";
            full_operation += IdToString(0, true);
            full_operation += ImmToString(0, false);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_LDPATCHVAR: {
            full_operation += "wide.ldpatchvar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_ISTRUE: {
            full_operation += "callruntime.istrue";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_RESUMEGENERATOR: {
            full_operation += "deprecated.resumegenerator";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::WIDE_STPATCHVAR: {
            full_operation += "wide.stpatchvar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_ISFALSE: {
            full_operation += "callruntime.isfalse";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_GETRESUMEMODE: {
            full_operation += "deprecated.getresumemode";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_LDLAZYMODULEVAR: {
            full_operation += "callruntime.ldlazymodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_GETTEMPLATEOBJECT: {
            full_operation += "deprecated.gettemplateobject";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDELDLAZYMODULEVAR: {
            full_operation += "callruntime.wideldlazymodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_DELOBJPROP: {
            full_operation += "deprecated.delobjprop";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_LDLAZYSENDABLEMODULEVAR: {
            full_operation += "callruntime.ldlazysendablemodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_SUSPENDGENERATOR: {
            full_operation += "deprecated.suspendgenerator";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDELDLAZYSENDABLEMODULEVAR: {
            full_operation += "callruntime.wideldlazysendablemodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_ASYNCFUNCTIONAWAITUNCAUGHT: {
            full_operation += "deprecated.asyncfunctionawaituncaught";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_SUPERCALLFORWARDALLARGS: {
            full_operation += "callruntime.supercallforwardallargs";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_COPYDATAPROPERTIES: {
            full_operation += "deprecated.copydataproperties";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_LDSENDABLELOCALMODULEVAR: {
            full_operation += "callruntime.ldsendablelocalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_SETOBJECTWITHPROTO: {
            full_operation += "deprecated.setobjectwithproto";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLRUNTIME_WIDELDSENDABLELOCALMODULEVAR: {
            full_operation += "callruntime.wideldsendablelocalmodulevar";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDOBJBYVALUE: {
            full_operation += "deprecated.ldobjbyvalue";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDSUPERBYVALUE: {
            full_operation += "deprecated.ldsuperbyvalue";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDOBJBYINDEX: {
            full_operation += "deprecated.ldobjbyindex";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += ImmToString(0, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_ASYNCFUNCTIONRESOLVE: {
            full_operation += "deprecated.asyncfunctionresolve";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_ASYNCFUNCTIONREJECT: {
            full_operation += "deprecated.asyncfunctionreject";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
            full_operation += RegToString(2, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_STLEXVAR: {
            full_operation += "deprecated.stlexvar";
            full_operation += ImmToString(0, true);
            full_operation += ImmToString(1, false);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_GETMODULENAMESPACE: {
            full_operation += "deprecated.getmodulenamespace";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_STMODULEVAR: {
            full_operation += "deprecated.stmodulevar";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDOBJBYNAME: {
            full_operation += "deprecated.ldobjbyname";
            full_operation += IdToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDSUPERBYNAME: {
            full_operation += "deprecated.ldsuperbyname";
            full_operation += IdToString(0, true);
            full_operation += RegToString(0, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDMODULEVAR: {
            full_operation += "deprecated.ldmodulevar";
            full_operation += IdToString(0, true);
            full_operation += ImmToString(0, false);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_STCONSTTOGLOBALRECORD: {
            full_operation += "deprecated.stconsttoglobalrecord";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_STLETTOGLOBALRECORD: {
            full_operation += "deprecated.stlettoglobalrecord";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_STCLASSTOGLOBALRECORD: {
            full_operation += "deprecated.stclasstoglobalrecord";
            full_operation += IdToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_LDHOMEOBJECT: {
            full_operation += "deprecated.ldhomeobject";
        } break;
        case panda::pandasm::Opcode::DEPRECATED_CREATEOBJECTHAVINGMETHOD: {
            full_operation += "deprecated.createobjecthavingmethod";
            full_operation += ImmToString(0, true);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_DYNAMICIMPORT: {
            full_operation += "deprecated.dynamicimport";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::DEPRECATED_ASYNCGENERATORREJECT: {
            full_operation += "deprecated.asyncgeneratorreject";
            full_operation += RegToString(0, true, print_args, first_arg_idx);
            full_operation += RegToString(1, false, print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::MOVX: {
            full_operation += "MOVX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::LDAX: {
            full_operation += "LDAX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::STAX: {
            full_operation += "STAX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::NEWX: {
            full_operation += "NEWX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::INITOBJX: {
            full_operation += "INITOBJX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLX: {
            full_operation += "CALLX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::CALLX_VIRT: {
            full_operation += "CALLX_VIRT";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::B_P_CALLIX: {
            full_operation += "B_P_CALLIX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::B_P_CALLIEX: {
            full_operation += "B_P_CALLIEX";
            full_operation += this->OperandsToString(print_args, first_arg_idx);
        } break;
        case panda::pandasm::Opcode::INVALID: {
            full_operation += "";
        } break;
    }
    return full_operation + endline;
}

} // namespace panda::pandasm
