/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef FL_JSON_S_H
#define FL_JSON_S_H

#include "flJson.h"

/* Chain Node Type -- json链的节点类型  */
typedef enum flCNT {
    flCNT_END,              // 结尾
    flCNT_OBJ,              // 对象 -- Object
    flCNT_ARR               // 数组 -- Array
} flCNT;

/* Chain Node Type(obj) and Key -- 对象型json节点和key(专用于flJsonChain_Get函数) */
#define flCNT_OBJ_K(key) flCNT_OBJ, (const char*)(key)

/* Chain Node Type(arr) and Index -- 数组型json节点和index(专用于flJsonChain_Get函数) */
#define flCNT_ARR_I(idx) flCNT_ARR, (size_t)(idx)

extern flJson* flJsonChain_Get(flJson* j, ...);




#endif