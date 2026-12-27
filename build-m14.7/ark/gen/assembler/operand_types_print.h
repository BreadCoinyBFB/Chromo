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

namespace panda::pandasm {
inline std::string OperandTypePrint(panda::pandasm::Opcode op) {
    switch (op) {
        case Opcode::LDUNDEFINED: {
                return "none";
        };
        case Opcode::LDNULL: {
                return "none";
        };
        case Opcode::LDTRUE: {
                return "none";
        };
        case Opcode::LDFALSE: {
                return "none";
        };
        case Opcode::CREATEEMPTYOBJECT: {
                return "none";
        };
        case Opcode::CREATEEMPTYARRAY: {
                return "imm";
        };
        case Opcode::CREATEARRAYWITHBUFFER: {
                return "imm_id";
        };
        case Opcode::CREATEOBJECTWITHBUFFER: {
                return "imm_id";
        };
        case Opcode::NEWOBJRANGE: {
                return "imm_imm_reg";
        };
        case Opcode::NEWLEXENV: {
                return "imm";
        };
        case Opcode::ADD2: {
                return "imm_reg";
        };
        case Opcode::SUB2: {
                return "imm_reg";
        };
        case Opcode::MUL2: {
                return "imm_reg";
        };
        case Opcode::DIV2: {
                return "imm_reg";
        };
        case Opcode::MOD2: {
                return "imm_reg";
        };
        case Opcode::EQ: {
                return "imm_reg";
        };
        case Opcode::NOTEQ: {
                return "imm_reg";
        };
        case Opcode::LESS: {
                return "imm_reg";
        };
        case Opcode::LESSEQ: {
                return "imm_reg";
        };
        case Opcode::GREATER: {
                return "imm_reg";
        };
        case Opcode::GREATEREQ: {
                return "imm_reg";
        };
        case Opcode::SHL2: {
                return "imm_reg";
        };
        case Opcode::SHR2: {
                return "imm_reg";
        };
        case Opcode::ASHR2: {
                return "imm_reg";
        };
        case Opcode::AND2: {
                return "imm_reg";
        };
        case Opcode::OR2: {
                return "imm_reg";
        };
        case Opcode::XOR2: {
                return "imm_reg";
        };
        case Opcode::EXP: {
                return "imm_reg";
        };
        case Opcode::TYPEOF: {
                return "imm";
        };
        case Opcode::TONUMBER: {
                return "imm";
        };
        case Opcode::TONUMERIC: {
                return "imm";
        };
        case Opcode::NEG: {
                return "imm";
        };
        case Opcode::NOT: {
                return "imm";
        };
        case Opcode::INC: {
                return "imm";
        };
        case Opcode::DEC: {
                return "imm";
        };
        case Opcode::ISTRUE: {
                return "none";
        };
        case Opcode::ISFALSE: {
                return "none";
        };
        case Opcode::ISIN: {
                return "imm_reg";
        };
        case Opcode::INSTANCEOF: {
                return "imm_reg";
        };
        case Opcode::STRICTNOTEQ: {
                return "imm_reg";
        };
        case Opcode::STRICTEQ: {
                return "imm_reg";
        };
        case Opcode::CALLARG0: {
                return "imm";
        };
        case Opcode::CALLARG1: {
                return "imm_reg";
        };
        case Opcode::CALLARGS2: {
                return "imm_reg_reg";
        };
        case Opcode::CALLARGS3: {
                return "imm_reg_reg_reg";
        };
        case Opcode::CALLTHIS0: {
                return "imm_reg";
        };
        case Opcode::CALLTHIS1: {
                return "imm_reg_reg";
        };
        case Opcode::CALLTHIS2: {
                return "imm_reg_reg_reg";
        };
        case Opcode::CALLTHIS3: {
                return "imm_reg_reg_reg_reg";
        };
        case Opcode::CALLTHISRANGE: {
                return "imm_imm_reg";
        };
        case Opcode::SUPERCALLTHISRANGE: {
                return "imm_imm_reg";
        };
        case Opcode::DEFINEFUNC: {
                return "imm_call_imm";
        };
        case Opcode::DEFINEMETHOD: {
                return "imm_call_imm";
        };
        case Opcode::DEFINECLASSWITHBUFFER: {
                return "imm_call_call_imm_reg";
        };
        case Opcode::GETNEXTPROPNAME: {
                return "reg";
        };
        case Opcode::LDOBJBYVALUE: {
                return "imm_reg";
        };
        case Opcode::STOBJBYVALUE: {
                return "imm_reg_reg";
        };
        case Opcode::LDSUPERBYVALUE: {
                return "imm_reg";
        };
        case Opcode::LDOBJBYINDEX: {
                return "imm_imm";
        };
        case Opcode::STOBJBYINDEX: {
                return "imm_reg_imm";
        };
        case Opcode::LDLEXVAR: {
                return "imm_imm";
        };
        case Opcode::STLEXVAR: {
                return "imm_imm";
        };
        case Opcode::LDA_STR: {
                return "string";
        };
        case Opcode::TRYLDGLOBALBYNAME: {
                return "imm_string";
        };
        case Opcode::TRYSTGLOBALBYNAME: {
                return "imm_string";
        };
        case Opcode::LDGLOBALVAR: {
                return "imm_string";
        };
        case Opcode::LDOBJBYNAME: {
                return "imm_string";
        };
        case Opcode::STOBJBYNAME: {
                return "imm_string_reg";
        };
        case Opcode::MOV: {
                return "reg_reg";
        };
        case Opcode::LDSUPERBYNAME: {
                return "imm_string";
        };
        case Opcode::STCONSTTOGLOBALRECORD: {
                return "imm_string";
        };
        case Opcode::STTOGLOBALRECORD: {
                return "imm_string";
        };
        case Opcode::LDTHISBYNAME: {
                return "imm_string";
        };
        case Opcode::STTHISBYNAME: {
                return "imm_string";
        };
        case Opcode::LDTHISBYVALUE: {
                return "imm";
        };
        case Opcode::STTHISBYVALUE: {
                return "imm_reg";
        };
        case Opcode::JMP: {
                return "label";
        };
        case Opcode::JEQZ: {
                return "label";
        };
        case Opcode::JNEZ: {
                return "label";
        };
        case Opcode::JSTRICTEQZ: {
                return "label";
        };
        case Opcode::JNSTRICTEQZ: {
                return "label";
        };
        case Opcode::JEQNULL: {
                return "label";
        };
        case Opcode::JNENULL: {
                return "label";
        };
        case Opcode::JSTRICTEQNULL: {
                return "label";
        };
        case Opcode::JNSTRICTEQNULL: {
                return "label";
        };
        case Opcode::JEQUNDEFINED: {
                return "label";
        };
        case Opcode::JNEUNDEFINED: {
                return "label";
        };
        case Opcode::JSTRICTEQUNDEFINED: {
                return "label";
        };
        case Opcode::JNSTRICTEQUNDEFINED: {
                return "label";
        };
        case Opcode::JEQ: {
                return "reg_label";
        };
        case Opcode::JNE: {
                return "reg_label";
        };
        case Opcode::JSTRICTEQ: {
                return "reg_label";
        };
        case Opcode::JNSTRICTEQ: {
                return "reg_label";
        };
        case Opcode::LDA: {
                return "reg";
        };
        case Opcode::STA: {
                return "reg";
        };
        case Opcode::LDAI: {
                return "imm";
        };
        case Opcode::FLDAI: {
                return "imm";
        };
        case Opcode::RETURN: {
                return "none";
        };
        case Opcode::RETURNUNDEFINED: {
                return "none";
        };
        case Opcode::GETPROPITERATOR: {
                return "none";
        };
        case Opcode::GETITERATOR: {
                return "imm";
        };
        case Opcode::CLOSEITERATOR: {
                return "imm_reg";
        };
        case Opcode::POPLEXENV: {
                return "none";
        };
        case Opcode::LDNAN: {
                return "none";
        };
        case Opcode::LDINFINITY: {
                return "none";
        };
        case Opcode::GETUNMAPPEDARGS: {
                return "none";
        };
        case Opcode::LDGLOBAL: {
                return "none";
        };
        case Opcode::LDNEWTARGET: {
                return "none";
        };
        case Opcode::LDTHIS: {
                return "none";
        };
        case Opcode::LDHOLE: {
                return "none";
        };
        case Opcode::CREATEREGEXPWITHLITERAL: {
                return "imm_string_imm";
        };
        case Opcode::CALLRANGE: {
                return "imm_imm_reg";
        };
        case Opcode::GETTEMPLATEOBJECT: {
                return "imm";
        };
        case Opcode::SETOBJECTWITHPROTO: {
                return "imm_reg";
        };
        case Opcode::STOWNBYVALUE: {
                return "imm_reg_reg";
        };
        case Opcode::STOWNBYINDEX: {
                return "imm_reg_imm";
        };
        case Opcode::STOWNBYNAME: {
                return "imm_string_reg";
        };
        case Opcode::GETMODULENAMESPACE: {
                return "imm";
        };
        case Opcode::STMODULEVAR: {
                return "imm";
        };
        case Opcode::LDLOCALMODULEVAR: {
                return "imm";
        };
        case Opcode::LDEXTERNALMODULEVAR: {
                return "imm";
        };
        case Opcode::STGLOBALVAR: {
                return "imm_string";
        };
        case Opcode::STOWNBYNAMEWITHNAMESET: {
                return "imm_string_reg";
        };
        case Opcode::ASYNCGENERATORREJECT: {
                return "reg";
        };
        case Opcode::STOWNBYVALUEWITHNAMESET: {
                return "imm_reg_reg";
        };
        case Opcode::LDSYMBOL: {
                return "none";
        };
        case Opcode::ASYNCFUNCTIONENTER: {
                return "none";
        };
        case Opcode::LDFUNCTION: {
                return "none";
        };
        case Opcode::DEBUGGER: {
                return "none";
        };
        case Opcode::CREATEGENERATOROBJ: {
                return "reg";
        };
        case Opcode::CREATEITERRESULTOBJ: {
                return "reg_reg";
        };
        case Opcode::CREATEOBJECTWITHEXCLUDEDKEYS: {
                return "imm_reg_reg";
        };
        case Opcode::NEWOBJAPPLY: {
                return "imm_reg";
        };
        case Opcode::NEWLEXENVWITHNAME: {
                return "imm_id";
        };
        case Opcode::CREATEASYNCGENERATOROBJ: {
                return "reg";
        };
        case Opcode::ASYNCGENERATORRESOLVE: {
                return "reg_reg_reg";
        };
        case Opcode::SUPERCALLSPREAD: {
                return "imm_reg";
        };
        case Opcode::APPLY: {
                return "imm_reg_reg";
        };
        case Opcode::SUPERCALLARROWRANGE: {
                return "imm_imm_reg";
        };
        case Opcode::DEFINEGETTERSETTERBYVALUE: {
                return "reg_reg_reg_reg";
        };
        case Opcode::DYNAMICIMPORT: {
                return "none";
        };
        case Opcode::RESUMEGENERATOR: {
                return "none";
        };
        case Opcode::GETRESUMEMODE: {
                return "none";
        };
        case Opcode::DELOBJPROP: {
                return "reg";
        };
        case Opcode::SUSPENDGENERATOR: {
                return "reg";
        };
        case Opcode::ASYNCFUNCTIONAWAITUNCAUGHT: {
                return "reg";
        };
        case Opcode::COPYDATAPROPERTIES: {
                return "reg";
        };
        case Opcode::STARRAYSPREAD: {
                return "reg_reg";
        };
        case Opcode::STSUPERBYVALUE: {
                return "imm_reg_reg";
        };
        case Opcode::ASYNCFUNCTIONRESOLVE: {
                return "reg";
        };
        case Opcode::ASYNCFUNCTIONREJECT: {
                return "reg";
        };
        case Opcode::COPYRESTARGS: {
                return "imm";
        };
        case Opcode::STSUPERBYNAME: {
                return "imm_string_reg";
        };
        case Opcode::LDBIGINT: {
                return "string";
        };
        case Opcode::NOP: {
                return "none";
        };
        case Opcode::SETGENERATORSTATE: {
                return "imm";
        };
        case Opcode::GETASYNCITERATOR: {
                return "imm";
        };
        case Opcode::LDPRIVATEPROPERTY: {
                return "imm_imm_imm";
        };
        case Opcode::STPRIVATEPROPERTY: {
                return "imm_imm_imm_reg";
        };
        case Opcode::TESTIN: {
                return "imm_imm_imm";
        };
        case Opcode::DEFINEFIELDBYNAME: {
                return "imm_string_reg";
        };
        case Opcode::DEFINEPROPERTYBYNAME: {
                return "imm_string_reg";
        };
        case Opcode::CALLRUNTIME_NOTIFYCONCURRENTRESULT: {
                return "none";
        };
        case Opcode::DEPRECATED_LDLEXENV: {
                return "none";
        };
        case Opcode::WIDE_CREATEOBJECTWITHEXCLUDEDKEYS: {
                return "imm_reg_reg";
        };
        case Opcode::THROW: {
                return "none";
        };
        case Opcode::CALLRUNTIME_DEFINEFIELDBYVALUE: {
                return "imm_reg_reg";
        };
        case Opcode::DEPRECATED_POPLEXENV: {
                return "none";
        };
        case Opcode::WIDE_NEWOBJRANGE: {
                return "imm_reg";
        };
        case Opcode::THROW_NOTEXISTS: {
                return "none";
        };
        case Opcode::CALLRUNTIME_DEFINEFIELDBYINDEX: {
                return "imm_imm_reg";
        };
        case Opcode::DEPRECATED_GETITERATORNEXT: {
                return "reg_reg";
        };
        case Opcode::WIDE_NEWLEXENV: {
                return "imm";
        };
        case Opcode::THROW_PATTERNNONCOERCIBLE: {
                return "none";
        };
        case Opcode::CALLRUNTIME_TOPROPERTYKEY: {
                return "none";
        };
        case Opcode::DEPRECATED_CREATEARRAYWITHBUFFER: {
                return "imm";
        };
        case Opcode::WIDE_NEWLEXENVWITHNAME: {
                return "imm_id";
        };
        case Opcode::THROW_DELETESUPERPROPERTY: {
                return "none";
        };
        case Opcode::CALLRUNTIME_CREATEPRIVATEPROPERTY: {
                return "imm_id";
        };
        case Opcode::DEPRECATED_CREATEOBJECTWITHBUFFER: {
                return "imm";
        };
        case Opcode::WIDE_CALLRANGE: {
                return "imm_reg";
        };
        case Opcode::THROW_CONSTASSIGNMENT: {
                return "reg";
        };
        case Opcode::CALLRUNTIME_DEFINEPRIVATEPROPERTY: {
                return "imm_imm_imm_reg";
        };
        case Opcode::DEPRECATED_TONUMBER: {
                return "reg";
        };
        case Opcode::WIDE_CALLTHISRANGE: {
                return "imm_reg";
        };
        case Opcode::THROW_IFNOTOBJECT: {
                return "reg";
        };
        case Opcode::CALLRUNTIME_CALLINIT: {
                return "imm_reg";
        };
        case Opcode::DEPRECATED_TONUMERIC: {
                return "reg";
        };
        case Opcode::WIDE_SUPERCALLTHISRANGE: {
                return "imm_reg";
        };
        case Opcode::THROW_UNDEFINEDIFHOLE: {
                return "reg_reg";
        };
        case Opcode::CALLRUNTIME_DEFINESENDABLECLASS: {
                return "imm_call_call_imm_reg";
        };
        case Opcode::DEPRECATED_NEG: {
                return "reg";
        };
        case Opcode::WIDE_SUPERCALLARROWRANGE: {
                return "imm_reg";
        };
        case Opcode::THROW_IFSUPERNOTCORRECTCALL: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_LDSENDABLECLASS: {
                return "imm";
        };
        case Opcode::DEPRECATED_NOT: {
                return "reg";
        };
        case Opcode::WIDE_LDOBJBYINDEX: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_LDSENDABLEEXTERNALMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_INC: {
                return "reg";
        };
        case Opcode::WIDE_STOBJBYINDEX: {
                return "reg_imm";
        };
        case Opcode::THROW_UNDEFINEDIFHOLEWITHNAME: {
                return "string";
        };
        case Opcode::CALLRUNTIME_WIDELDSENDABLEEXTERNALMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_DEC: {
                return "reg";
        };
        case Opcode::WIDE_STOWNBYINDEX: {
                return "reg_imm";
        };
        case Opcode::CALLRUNTIME_NEWSENDABLEENV: {
                return "imm";
        };
        case Opcode::DEPRECATED_CALLARG0: {
                return "reg";
        };
        case Opcode::WIDE_COPYRESTARGS: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_WIDENEWSENDABLEENV: {
                return "imm";
        };
        case Opcode::DEPRECATED_CALLARG1: {
                return "reg_reg";
        };
        case Opcode::WIDE_LDLEXVAR: {
                return "imm_imm";
        };
        case Opcode::CALLRUNTIME_STSENDABLEVAR: {
                return "imm_imm";
        };
        case Opcode::DEPRECATED_CALLARGS2: {
                return "reg_reg_reg";
        };
        case Opcode::WIDE_STLEXVAR: {
                return "imm_imm";
        };
        case Opcode::DEPRECATED_CALLARGS3: {
                return "reg_reg_reg_reg";
        };
        case Opcode::WIDE_GETMODULENAMESPACE: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_WIDESTSENDABLEVAR: {
                return "imm_imm";
        };
        case Opcode::DEPRECATED_CALLRANGE: {
                return "imm_reg";
        };
        case Opcode::WIDE_STMODULEVAR: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_LDSENDABLEVAR: {
                return "imm_imm";
        };
        case Opcode::DEPRECATED_CALLSPREAD: {
                return "reg_reg_reg";
        };
        case Opcode::WIDE_LDLOCALMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_CALLTHISRANGE: {
                return "imm_reg";
        };
        case Opcode::WIDE_LDEXTERNALMODULEVAR: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_WIDELDSENDABLEVAR: {
                return "imm_imm";
        };
        case Opcode::DEPRECATED_DEFINECLASSWITHBUFFER: {
                return "call_imm_imm_reg_reg";
        };
        case Opcode::WIDE_LDPATCHVAR: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_ISTRUE: {
                return "imm";
        };
        case Opcode::DEPRECATED_RESUMEGENERATOR: {
                return "reg";
        };
        case Opcode::WIDE_STPATCHVAR: {
                return "imm";
        };
        case Opcode::CALLRUNTIME_ISFALSE: {
                return "imm";
        };
        case Opcode::DEPRECATED_GETRESUMEMODE: {
                return "reg";
        };
        case Opcode::CALLRUNTIME_LDLAZYMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_GETTEMPLATEOBJECT: {
                return "reg";
        };
        case Opcode::CALLRUNTIME_WIDELDLAZYMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_DELOBJPROP: {
                return "reg_reg";
        };
        case Opcode::CALLRUNTIME_LDLAZYSENDABLEMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_SUSPENDGENERATOR: {
                return "reg_reg";
        };
        case Opcode::CALLRUNTIME_WIDELDLAZYSENDABLEMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_ASYNCFUNCTIONAWAITUNCAUGHT: {
                return "reg_reg";
        };
        case Opcode::CALLRUNTIME_SUPERCALLFORWARDALLARGS: {
                return "reg";
        };
        case Opcode::DEPRECATED_COPYDATAPROPERTIES: {
                return "reg_reg";
        };
        case Opcode::CALLRUNTIME_LDSENDABLELOCALMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_SETOBJECTWITHPROTO: {
                return "reg_reg";
        };
        case Opcode::CALLRUNTIME_WIDELDSENDABLELOCALMODULEVAR: {
                return "imm";
        };
        case Opcode::DEPRECATED_LDOBJBYVALUE: {
                return "reg_reg";
        };
        case Opcode::DEPRECATED_LDSUPERBYVALUE: {
                return "reg_reg";
        };
        case Opcode::DEPRECATED_LDOBJBYINDEX: {
                return "reg_imm";
        };
        case Opcode::DEPRECATED_ASYNCFUNCTIONRESOLVE: {
                return "reg_reg_reg";
        };
        case Opcode::DEPRECATED_ASYNCFUNCTIONREJECT: {
                return "reg_reg_reg";
        };
        case Opcode::DEPRECATED_STLEXVAR: {
                return "imm_imm_reg";
        };
        case Opcode::DEPRECATED_GETMODULENAMESPACE: {
                return "string";
        };
        case Opcode::DEPRECATED_STMODULEVAR: {
                return "string";
        };
        case Opcode::DEPRECATED_LDOBJBYNAME: {
                return "string_reg";
        };
        case Opcode::DEPRECATED_LDSUPERBYNAME: {
                return "string_reg";
        };
        case Opcode::DEPRECATED_LDMODULEVAR: {
                return "string_imm";
        };
        case Opcode::DEPRECATED_STCONSTTOGLOBALRECORD: {
                return "string";
        };
        case Opcode::DEPRECATED_STLETTOGLOBALRECORD: {
                return "string";
        };
        case Opcode::DEPRECATED_STCLASSTOGLOBALRECORD: {
                return "string";
        };
        case Opcode::DEPRECATED_LDHOMEOBJECT: {
                return "none";
        };
        case Opcode::DEPRECATED_CREATEOBJECTHAVINGMETHOD: {
                return "imm";
        };
        case Opcode::DEPRECATED_DYNAMICIMPORT: {
                return "reg";
        };
        case Opcode::DEPRECATED_ASYNCGENERATORREJECT: {
                return "reg_reg";
        };
        default:
            return "undefined";
    }
}
}
