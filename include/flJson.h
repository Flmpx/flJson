/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef FL_JSON_H
#define FL_JSON_H

#include <stdlib.h>
#include <stdbool.h>



#define FL_JSON_VERSION_MAJOR 0
#define FL_JSON_VERSION_MINOR 3
#define FL_JSON_VERSION_PATCH 0
#define FL_JSON_VERSION "0.3.0"



/* JSON的类型(共七种) */
typedef enum flJsonType {
    flJsonTypeLL            = 1L << 0,          // 整型
    flJsonTypeDouble        = 1L << 1,          // 浮点型
    flJsonTypeString        = 1L << 2,          // 字符串型
    flJsonTypeNull          = 1L << 3,          // 空
    flJsonTypeBool          = 1L << 4,          // 布尔型
    flJsonTypeObject        = 1L << 5,          // 对象型
    flJsonTypeArray         = 1L << 6           // 数组型
} flJsonType;

/* 部分函数的返回值 */
typedef enum flRet {
    flRet_Suc,                  // 成功操作, 比如插入成功
    flRet_Error,                // 重大错误, 比如无法分配内存
    flRet_Warn,                 // 警告, 比如类型错误
    flRet_None,                 // 操作无效, 比如删除不存在的键
} flRet;

/* JSON本体 */
typedef struct flJson {
    flJsonType type_;        // json的类型标志
    union {
        long long valLL_;  
        double valDouble_;
        char* valString_;    // 字符串传入时会自动生成副本
        bool valBool_;

        /* 数组型 */
        struct {
            /* 只需记录各字段的指针即可, hmfocx库会自行处理其他内容 */
            void** array_;      
            size_t size_;
            size_t cap_;
        } valArray_;

        /* 对象型 */
        struct {    
            void* entrys_;
            int* status_;
            size_t size_;
            size_t cap_;
        } valObject_;
    };
    size_t refCount_;         // 引用计数, 为 0 时即是释放内存时机
} flJson;

/* 对象型JSON迭代器 */
typedef struct flJsonObjectIter {
    void* entrys_;
    int* status_;
    size_t cap_;
    size_t idx_;
} flJsonObjectIter;

/* 数组型JSON迭代器 */
typedef struct flJsonArrayIter {
    void** array_;
    size_t size_;
    size_t idx_;
} flJsonArrayIter;



/* JSON类型的判断 */

extern bool flJson_CheckType(const flJson* j, flJsonType type);

/* 空JSON的相关操作函数 */

extern flJson* flJsonNull_New();

/* 整型JSON的相关操作函数 */

extern flJson* flJsonLL_New(long long ll);
extern long long* flJsonLL_Get(flJson* jll);

/* 浮点型JSON的相关操作函数 */

extern flJson* flJsonDouble_New(double d);
extern double* flJsonDouble_Get(flJson* jd);

/* 布尔型JSON的相关操作函数 */

extern flJson* flJsonBool_New(bool b);
extern bool* flJsonBool_Get(flJson* jb);

/* 字符串型JSON的相关操作函数 */

extern flJson* flJsonString_New(const char* s);
extern char* flJsonString_Get(flJson* js);

/* 数组型JSON的相关操作函数 */

extern flJson* flJsonArray_New();
extern size_t flJsonArray_Size(const flJson* ja);
extern flRet flJsonArray_Add(flJson* ja, flJson* j, size_t idx);
extern flJson* flJsonArray_Get(flJson* ja, size_t idx);
extern flRet flJsonArray_Del(flJson* ja, size_t idx);

extern void flJsonArrayIter_Init(flJsonArrayIter* jai, const flJson* ja);
extern bool flJsonArrayIter_HasCur(flJsonArrayIter* jai);
extern flJson* flJsonArrayIter_Cur(flJsonArrayIter* jai);
extern void flJsonArrayIter_MoveNext(flJsonArrayIter* jai);

/* 对象型JSON的相关操作函数 */

extern flJson* flJsonObject_New();
extern size_t flJsonObject_Size(const flJson* jo);
extern flRet flJsonObject_Add(flJson* jo, const char* key, flJson* j);
extern flJson* flJsonObject_Get(flJson* jo, const char* key);
extern flRet flJsonObject_Del(flJson* jo, const char* key);

extern void flJsonObjectIter_Init(flJsonObjectIter* joi, const flJson* jo);
extern bool flJsonObjectIter_HasCur(flJsonObjectIter* joi);
extern flJson* flJsonObjectIter_CurVal(flJsonObjectIter* joi);
extern const char* flJsonObjectIter_CurKey(flJsonObjectIter* joi);
extern void flJsonObjectIter_MoveNext(flJsonObjectIter* joi);

/* 增加/减少JSON节点的引用 */

extern void flJson_UnRef(flJson* j);
extern flJson* flJson_Ref(flJson* j);

/* 字符串 --> JSON树 */

extern flJson* flJson_Parse(const char* str);
extern flJson* flJson_ParseWithLength(const char* str, size_t len);

/* JSON树 --> 字符串 */

extern char* flJson_Dump(const flJson* j);

#endif
