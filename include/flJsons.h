/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef FL_JSON_S_H
#define FL_JSON_S_H

#include "flJson.h"

/* JSON Chain Node Type -- JSON链中节点的类型  */
typedef enum flCNT {
    flCNT_END,              // 结尾
    flCNT_OBJ,              // 对象型 -- Object
    flCNT_ARR               // 数组型 -- Array
} flCNT;

/* JSON Chain Node Type(obj) and Key -- 对象型JSON节点类型和键(用于 `flJsonChain_Get()` 函数) */
#define flCNT_OBJ_K(key) flCNT_OBJ, (const char*)(key)

/* JSON Chain Node Type(arr) and Index -- 数组型JSON节点类型和下标(用于 `flJsonChain_Get()` 函数) */
#define flCNT_ARR_I(idx) flCNT_ARR, (size_t)(idx)

extern flJson* flJsonChain_Get(flJson* j, ...);




extern flRet flJsonArray_AddN(flJson* ja, size_t idx);
extern flRet flJsonArray_AddL(flJson* ja, long long l, size_t idx);
extern flRet flJsonArray_AddS(flJson* ja, const char* s, size_t idx);
extern flRet flJsonArray_AddD(flJson* ja, double d, size_t idx);
extern flRet flJsonArray_AddB(flJson* ja, bool b, size_t idx);


extern flRet flJsonObject_AddN(flJson* jo, const char* key);
extern flRet flJsonObject_AddL(flJson* jo, const char* key, long long l);
extern flRet flJsonObject_AddS(flJson* jo, const char* key, const char* s);
extern flRet flJsonObject_AddD(flJson* jo, const char* key, double d);
extern flRet flJsonObject_AddB(flJson* jo, const char* key, bool b);

#endif