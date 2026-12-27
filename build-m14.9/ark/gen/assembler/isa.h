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

#define PANDA_INSTRUCTION_LIST(_)  \
_(LDUNDEFINED, "ldundefined", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDNULL, "ldnull", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDTRUE, "ldtrue", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDFALSE, "ldfalse", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEEMPTYOBJECT, "createemptyobject", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEEMPTYARRAY, "createemptyarray", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEARRAYWITHBUFFER, "createarraywithbuffer", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEOBJECTWITHBUFFER, "createobjectwithbuffer", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NEWOBJRANGE, "newobjrange", IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NEWLEXENV, "newlexenv", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ADD2, "add2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SUB2, "sub2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(MUL2, "mul2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DIV2, "div2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(MOD2, "mod2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(EQ, "eq", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NOTEQ, "noteq", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LESS, "less", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LESSEQ, "lesseq", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GREATER, "greater", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GREATEREQ, "greatereq", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SHL2, "shl2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SHR2, "shr2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASHR2, "ashr2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(AND2, "and2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(OR2, "or2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(XOR2, "xor2", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(EXP, "exp", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(TYPEOF, "typeof", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(TONUMBER, "tonumber", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(TONUMERIC, "tonumeric", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NEG, "neg", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NOT, "not", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(INC, "inc", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEC, "dec", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ISTRUE, "istrue", NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ISFALSE, "isfalse", NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ISIN, "isin", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(INSTANCEOF, "instanceof", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STRICTNOTEQ, "strictnoteq", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STRICTEQ, "stricteq", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLARG0, "callarg0", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLARG1, "callarg1", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLARGS2, "callargs2", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLARGS3, "callargs3", IMM_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(CALLTHIS0, "callthis0", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLTHIS1, "callthis1", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLTHIS2, "callthis2", IMM_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(CALLTHIS3, "callthis3", IMM_V_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, 3}}))  \
_(CALLTHISRANGE, "callthisrange", IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SUPERCALLTHISRANGE, "supercallthisrange", IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEFINEFUNC, "definefunc", IMM_ID_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::METHOD_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEFINEMETHOD, "definemethod", IMM_ID_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE | InstFlags::METHOD_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEFINECLASSWITHBUFFER, "defineclasswithbuffer", IMM_ID_ID_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::METHOD_ID | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETNEXTPROPNAME, "getnextpropname", V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDOBJBYVALUE, "ldobjbyvalue", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOBJBYVALUE, "stobjbyvalue", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDSUPERBYVALUE, "ldsuperbyvalue", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDOBJBYINDEX, "ldobjbyindex", IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOBJBYINDEX, "stobjbyindex", IMM_V_IMM, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDLEXVAR, "ldlexvar", IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STLEXVAR, "stlexvar", IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDA_STR, "lda.str", ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::THROWING | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(TRYLDGLOBALBYNAME, "tryldglobalbyname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(TRYSTGLOBALBYNAME, "trystglobalbyname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDGLOBALVAR, "ldglobalvar", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDOBJBYNAME, "ldobjbyname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOBJBYNAME, "stobjbyname", IMM_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(MOV, "mov", V_V, 16, (InstFlags::NONE), 0, (std::array<int, 4>{{1, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDSUPERBYNAME, "ldsuperbyname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STCONSTTOGLOBALRECORD, "stconsttoglobalrecord", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STTOGLOBALRECORD, "sttoglobalrecord", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDTHISBYNAME, "ldthisbyname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STTHISBYNAME, "stthisbyname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDTHISBYVALUE, "ldthisbyvalue", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STTHISBYVALUE, "stthisbyvalue", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JMP, "jmp", ID, 0, (InstFlags::NONE | InstFlags::JUMP), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JEQZ, "jeqz", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNEZ, "jnez", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JSTRICTEQZ, "jstricteqz", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNSTRICTEQZ, "jnstricteqz", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JEQNULL, "jeqnull", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNENULL, "jnenull", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JSTRICTEQNULL, "jstricteqnull", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNSTRICTEQNULL, "jnstricteqnull", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JEQUNDEFINED, "jequndefined", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNEUNDEFINED, "jneundefined", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JSTRICTEQUNDEFINED, "jstrictequndefined", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNSTRICTEQUNDEFINED, "jnstrictequndefined", ID, 0, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JEQ, "jeq", V_ID, 8, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNE, "jne", V_ID, 8, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JSTRICTEQ, "jstricteq", V_ID, 8, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(JNSTRICTEQ, "jnstricteq", V_ID, 8, (InstFlags::NONE | InstFlags::JUMP | InstFlags::COND | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDA, "lda", V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STA, "sta", V, 8, (InstFlags::NONE | InstFlags::ACC_READ), 0, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDAI, "ldai", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(FLDAI, "fldai", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(RETURN, "return", NONE, 0, (InstFlags::NONE | InstFlags::RETURN | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(RETURNUNDEFINED, "returnundefined", NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETPROPITERATOR, "getpropiterator", NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETITERATOR, "getiterator", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CLOSEITERATOR, "closeiterator", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(POPLEXENV, "poplexenv", NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDNAN, "ldnan", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDINFINITY, "ldinfinity", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETUNMAPPEDARGS, "getunmappedargs", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDGLOBAL, "ldglobal", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDNEWTARGET, "ldnewtarget", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDTHIS, "ldthis", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDHOLE, "ldhole", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEREGEXPWITHLITERAL, "createregexpwithliteral", IMM_ID_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRANGE, "callrange", IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETTEMPLATEOBJECT, "gettemplateobject", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SETOBJECTWITHPROTO, "setobjectwithproto", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOWNBYVALUE, "stownbyvalue", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOWNBYINDEX, "stownbyindex", IMM_V_IMM, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOWNBYNAME, "stownbyname", IMM_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETMODULENAMESPACE, "getmodulenamespace", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STMODULEVAR, "stmodulevar", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDLOCALMODULEVAR, "ldlocalmodulevar", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDEXTERNALMODULEVAR, "ldexternalmodulevar", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STGLOBALVAR, "stglobalvar", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOWNBYNAMEWITHNAMESET, "stownbynamewithnameset", IMM_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASYNCGENERATORREJECT, "asyncgeneratorreject", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STOWNBYVALUEWITHNAMESET, "stownbyvaluewithnameset", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDSYMBOL, "ldsymbol", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASYNCFUNCTIONENTER, "asyncfunctionenter", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDFUNCTION, "ldfunction", NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEBUGGER, "debugger", NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEGENERATOROBJ, "creategeneratorobj", V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEITERRESULTOBJ, "createiterresultobj", V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEOBJECTWITHEXCLUDEDKEYS, "createobjectwithexcludedkeys", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NEWOBJAPPLY, "newobjapply", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NEWLEXENVWITHNAME, "newlexenvwithname", IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CREATEASYNCGENERATOROBJ, "createasyncgeneratorobj", V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASYNCGENERATORRESOLVE, "asyncgeneratorresolve", V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(SUPERCALLSPREAD, "supercallspread", IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(APPLY, "apply", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SUPERCALLARROWRANGE, "supercallarrowrange", IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEFINEGETTERSETTERBYVALUE, "definegettersetterbyvalue", V_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, 3}}))  \
_(DYNAMICIMPORT, "dynamicimport", NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(RESUMEGENERATOR, "resumegenerator", NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETRESUMEMODE, "getresumemode", NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DELOBJPROP, "delobjprop", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SUSPENDGENERATOR, "suspendgenerator", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASYNCFUNCTIONAWAITUNCAUGHT, "asyncfunctionawaituncaught", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(COPYDATAPROPERTIES, "copydataproperties", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STARRAYSPREAD, "starrayspread", V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STSUPERBYVALUE, "stsuperbyvalue", IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASYNCFUNCTIONRESOLVE, "asyncfunctionresolve", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(ASYNCFUNCTIONREJECT, "asyncfunctionreject", V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(COPYRESTARGS, "copyrestargs", IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STSUPERBYNAME, "stsuperbyname", IMM_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDBIGINT, "ldbigint", ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NOP, "nop", NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(SETGENERATORSTATE, "setgeneratorstate", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(GETASYNCITERATOR, "getasynciterator", IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDPRIVATEPROPERTY, "ldprivateproperty", IMM_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STPRIVATEPROPERTY, "stprivateproperty", IMM_IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(TESTIN, "testin", IMM_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEFINEFIELDBYNAME, "definefieldbyname", IMM_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEFINEPROPERTYBYNAME, "definepropertybyname", IMM_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_NOTIFYCONCURRENTRESULT, "callruntime.notifyconcurrentresult", PREF_NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDLEXENV, "deprecated.ldlexenv", PREF_NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_CREATEOBJECTWITHEXCLUDEDKEYS, "wide.createobjectwithexcludedkeys", PREF_IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW, "throw", PREF_NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_DEFINEFIELDBYVALUE, "callruntime.definefieldbyvalue", PREF_IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_POPLEXENV, "deprecated.poplexenv", PREF_NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_NEWOBJRANGE, "wide.newobjrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_NOTEXISTS, "throw.notexists", PREF_NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_DEFINEFIELDBYINDEX, "callruntime.definefieldbyindex", PREF_IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_GETITERATORNEXT, "deprecated.getiteratornext", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_NEWLEXENV, "wide.newlexenv", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_PATTERNNONCOERCIBLE, "throw.patternnoncoercible", PREF_NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_TOPROPERTYKEY, "callruntime.topropertykey", PREF_NONE, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CREATEARRAYWITHBUFFER, "deprecated.createarraywithbuffer", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_NEWLEXENVWITHNAME, "wide.newlexenvwithname", PREF_IMM_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_DELETESUPERPROPERTY, "throw.deletesuperproperty", PREF_NONE, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_CREATEPRIVATEPROPERTY, "callruntime.createprivateproperty", PREF_IMM_ID, 0, (InstFlags::NONE | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CREATEOBJECTWITHBUFFER, "deprecated.createobjectwithbuffer", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_CALLRANGE, "wide.callrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_CONSTASSIGNMENT, "throw.constassignment", PREF_V, 8, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_DEFINEPRIVATEPROPERTY, "callruntime.defineprivateproperty", PREF_IMM_IMM_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_TONUMBER, "deprecated.tonumber", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_CALLTHISRANGE, "wide.callthisrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_IFNOTOBJECT, "throw.ifnotobject", PREF_V, 8, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_CALLINIT, "callruntime.callinit", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_TONUMERIC, "deprecated.tonumeric", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_SUPERCALLTHISRANGE, "wide.supercallthisrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_UNDEFINEDIFHOLE, "throw.undefinedifhole", PREF_V_V, 8, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_DEFINESENDABLECLASS, "callruntime.definesendableclass", PREF_IMM_ID_ID_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::METHOD_ID | InstFlags::LITERALARRAY_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_NEG, "deprecated.neg", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_SUPERCALLARROWRANGE, "wide.supercallarrowrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_IFSUPERNOTCORRECTCALL, "throw.ifsupernotcorrectcall", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_LDSENDABLECLASS, "callruntime.ldsendableclass", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_NOT, "deprecated.not", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_LDOBJBYINDEX, "wide.ldobjbyindex", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_LDSENDABLEEXTERNALMODULEVAR, "callruntime.ldsendableexternalmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_INC, "deprecated.inc", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_STOBJBYINDEX, "wide.stobjbyindex", PREF_V_IMM, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(THROW_UNDEFINEDIFHOLEWITHNAME, "throw.undefinedifholewithname", PREF_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDELDSENDABLEEXTERNALMODULEVAR, "callruntime.wideldsendableexternalmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_DEC, "deprecated.dec", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_STOWNBYINDEX, "wide.stownbyindex", PREF_V_IMM, 8, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_NEWSENDABLEENV, "callruntime.newsendableenv", PREF_IMM, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLARG0, "deprecated.callarg0", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_COPYRESTARGS, "wide.copyrestargs", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDENEWSENDABLEENV, "callruntime.widenewsendableenv", PREF_IMM, 0, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLARG1, "deprecated.callarg1", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_LDLEXVAR, "wide.ldlexvar", PREF_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_STSENDABLEVAR, "callruntime.stsendablevar", PREF_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLARGS2, "deprecated.callargs2", PREF_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(WIDE_STLEXVAR, "wide.stlexvar", PREF_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLARGS3, "deprecated.callargs3", PREF_V_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, 3}}))  \
_(WIDE_GETMODULENAMESPACE, "wide.getmodulenamespace", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDESTSENDABLEVAR, "callruntime.widestsendablevar", PREF_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLRANGE, "deprecated.callrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_STMODULEVAR, "wide.stmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_LDSENDABLEVAR, "callruntime.ldsendablevar", PREF_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLSPREAD, "deprecated.callspread", PREF_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(WIDE_LDLOCALMODULEVAR, "wide.ldlocalmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CALLTHISRANGE, "deprecated.callthisrange", PREF_IMM_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_LDEXTERNALMODULEVAR, "wide.ldexternalmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDELDSENDABLEVAR, "callruntime.wideldsendablevar", PREF_IMM_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_DEFINECLASSWITHBUFFER, "deprecated.defineclasswithbuffer", PREF_ID_IMM_IMM_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::METHOD_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_LDPATCHVAR, "wide.ldpatchvar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_ISTRUE, "callruntime.istrue", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_RESUMEGENERATOR, "deprecated.resumegenerator", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(WIDE_STPATCHVAR, "wide.stpatchvar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_ISFALSE, "callruntime.isfalse", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_GETRESUMEMODE, "deprecated.getresumemode", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_LDLAZYMODULEVAR, "callruntime.ldlazymodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_GETTEMPLATEOBJECT, "deprecated.gettemplateobject", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDELDLAZYMODULEVAR, "callruntime.wideldlazymodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_DELOBJPROP, "deprecated.delobjprop", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_LDLAZYSENDABLEMODULEVAR, "callruntime.ldlazysendablemodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_SUSPENDGENERATOR, "deprecated.suspendgenerator", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDELDLAZYSENDABLEMODULEVAR, "callruntime.wideldlazysendablemodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_ASYNCFUNCTIONAWAITUNCAUGHT, "deprecated.asyncfunctionawaituncaught", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_SUPERCALLFORWARDALLARGS, "callruntime.supercallforwardallargs", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_COPYDATAPROPERTIES, "deprecated.copydataproperties", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_LDSENDABLELOCALMODULEVAR, "callruntime.ldsendablelocalmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_SETOBJECTWITHPROTO, "deprecated.setobjectwithproto", PREF_V_V, 8, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLRUNTIME_WIDELDSENDABLELOCALMODULEVAR, "callruntime.wideldsendablelocalmodulevar", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDOBJBYVALUE, "deprecated.ldobjbyvalue", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDSUPERBYVALUE, "deprecated.ldsuperbyvalue", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDOBJBYINDEX, "deprecated.ldobjbyindex", PREF_V_IMM, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_ASYNCFUNCTIONRESOLVE, "deprecated.asyncfunctionresolve", PREF_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(DEPRECATED_ASYNCFUNCTIONREJECT, "deprecated.asyncfunctionreject", PREF_V_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, 2, INVALID_REG_IDX}}))  \
_(DEPRECATED_STLEXVAR, "deprecated.stlexvar", PREF_IMM_IMM_V, 8, (InstFlags::NONE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_GETMODULENAMESPACE, "deprecated.getmodulenamespace", PREF_ID, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_STMODULEVAR, "deprecated.stmodulevar", PREF_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDOBJBYNAME, "deprecated.ldobjbyname", PREF_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDSUPERBYNAME, "deprecated.ldsuperbyname", PREF_ID_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDMODULEVAR, "deprecated.ldmodulevar", PREF_ID_IMM, 0, (InstFlags::NONE | InstFlags::ACC_WRITE | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_STCONSTTOGLOBALRECORD, "deprecated.stconsttoglobalrecord", PREF_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_STLETTOGLOBALRECORD, "deprecated.stlettoglobalrecord", PREF_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_STCLASSTOGLOBALRECORD, "deprecated.stclasstoglobalrecord", PREF_ID, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::STRING_ID), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_LDHOMEOBJECT, "deprecated.ldhomeobject", PREF_NONE, 0, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_CREATEOBJECTHAVINGMETHOD, "deprecated.createobjecthavingmethod", PREF_IMM, 0, (InstFlags::NONE | InstFlags::ACC_READ | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_DYNAMICIMPORT, "deprecated.dynamicimport", PREF_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(DEPRECATED_ASYNCGENERATORREJECT, "deprecated.asyncgeneratorreject", PREF_V_V, 8, (InstFlags::NONE | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, 1, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(MOVX , "MOVX", NONE, 0, (InstFlags::PSEUDO), 0, (std::array<int, 4>{{1, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(LDAX , "LDAX", NONE, 0, (InstFlags::PSEUDO | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{0, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(STAX , "STAX", NONE, 0, (InstFlags::PSEUDO | InstFlags::ACC_READ), 0, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(NEWX , "NEWX", NONE, 0, (InstFlags::PSEUDO), 0, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(INITOBJX , "INITOBJX", NONE, 0, (InstFlags::PSEUDO | InstFlags::CALL | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLX , "CALLX", NONE, 0, (InstFlags::PSEUDO | InstFlags::CALL | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(CALLX_VIRT , "CALLX_VIRT", NONE, 0, (InstFlags::PSEUDO | InstFlags::CALL | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(B_P_CALLIX , "B_P_CALLIX", NONE, 0, (InstFlags::PSEUDO | InstFlags::CALL | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \
_(B_P_CALLIEX , "B_P_CALLIEX", NONE, 0, (InstFlags::PSEUDO | InstFlags::CALL | InstFlags::ACC_WRITE), INVALID_REG_IDX, (std::array<int, 4>{{INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX, INVALID_REG_IDX}}))  \

