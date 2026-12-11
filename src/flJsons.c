/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */


#include "../include/flJsons.h"
#include <stdarg.h>

/**
 * 获取JSON链的中最后一个节点
 * 
 * @note - 每个JSON节点都需要在前面先写明类型(`flCNT_ARR` 或 `flCNT_OBJ`), 然后便是 `key` 或者 `index` 了  
 * @note - 注意 `index` 必须是 `size_t` 类型, 可以使用 `flCNT_OBJ_K` 或者 `flCNT_ARR_I` 宏来进行, 可以避免这个问题
 * @note - 最终必须使用 `flCNT_END` 来结束, 否则是 `未定义行为`
 * 
 * @return - 如果不存在此条链路, 返回 `NULL`
 * @return - 传入的 `j` 为 `NULL`时, 返回 `NULL`
 */
flJson* flJsonChain_Get(flJson* j, ...) {
    va_list v;
    va_start(v, j);

    flCNT t = flCNT_END;
    while (j != NULL && (t = va_arg(v, flCNT)) != flCNT_END) {
        switch (t) {
            case flCNT_OBJ: {
                const char* key = va_arg(v, const char*);
                j = flJsonObject_Get(j, key);
            }
            break;

            case flCNT_ARR: {
                size_t idx = va_arg(v, size_t);
                j = flJsonArray_Get(j, idx);
            }
            break;

            default: {
                j = NULL;
            }
        }
    }
    va_end(v);

    return j;
}


/**
 * 在数组指定位置插入空JSON
 * 
 * @note - 其他内容与 `flJsonArray_Add()` 保持一致
 */
flRet flJsonArray_AddN(flJson* ja, size_t idx) {
    flJson* j = flJsonNull_New();
    if (j == NULL) {
        return flRet_Error;
    }

    flRet ret = flJsonArray_Add(ja, j, idx);

    flJson_UnRef(j);

    return ret;
}

/**
 * 在数组指定位置插入整型JSON
 * 
 * @note - 其他内容与 `flJsonArray_Add()` 保持一致
 */
flRet flJsonArray_AddL(flJson* ja, long long l, size_t idx) {
    flJson* j = flJsonLL_New(l);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonArray_Add(ja, j, idx);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 在数组指定位置插入字符串型JSON
 * 
 * @note - 其他内容与 `flJsonArray_Add()` 保持一致
 */
flRet flJsonArray_AddS(flJson* ja, const char* s, size_t idx) {
    flJson* j = flJsonString_New(s);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonArray_Add(ja, j, idx);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 在数组指定位置插入浮点型JSON
 * 
 * @note - 其他内容与 `flJsonArray_Add()` 保持一致
 */
flRet flJsonArray_AddD(flJson* ja, double d, size_t idx) {
    flJson* j = flJsonDouble_New(d);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonArray_Add(ja, j, idx);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 在数组指定位置插入布尔型JSON
 * 
 * @note - 其他内容与 `flJsonArray_Add()` 保持一致
 */
flRet flJsonArray_AddB(flJson* ja, bool b, size_t idx) {
    flJson* j = flJsonBool_New(b);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonArray_Add(ja, j, idx);

    flJson_UnRef(j);
    
    return ret;
}


/**
 * 添加条目(key和空JSON)到对象中
 * 
 * @note - 其他内容与 `flJsonObject_Add()` 保持一致
 */
flRet flJsonObject_AddN(flJson* jo, const char* key) {
    flJson* j = flJsonNull_New();
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonObject_Add(jo, key, j);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 添加条目(key和整型JSON)到对象中
 * 
 * @note - 其他内容与 `flJsonObject_Add()` 保持一致
 */
flRet flJsonObject_AddL(flJson* jo, const char* key, long long l) {
    flJson* j = flJsonLL_New(l);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonObject_Add(jo, key, j);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 添加条目(key和字符串型JSON)到对象中
 * 
 * @note - 其他内容与 `flJsonObject_Add()` 保持一致
 */
flRet flJsonObject_AddS(flJson* jo, const char* key, const char* s) {
    flJson* j = flJsonString_New(s);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonObject_Add(jo, key, j);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 添加条目(key和浮点型JSON)到对象中
 * 
 * @note - 其他内容与 `flJsonObject_Add()` 保持一致
 */
flRet flJsonObject_AddD(flJson* jo, const char* key, double d) {
    flJson* j = flJsonDouble_New(d);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonObject_Add(jo, key, j);

    flJson_UnRef(j);
    
    return ret;
}

/**
 * 添加条目(key和布尔型JSON)到对象中
 * 
 * @note - 其他内容与 `flJsonObject_Add()` 保持一致
 */
flRet flJsonObject_AddB(flJson* jo, const char* key, bool b) {
    flJson* j = flJsonBool_New(b);
    if (j == NULL) {
        return flRet_Error;
    }
    
    flRet ret = flJsonObject_Add(jo, key, j);

    flJson_UnRef(j);
    
    return ret;
}