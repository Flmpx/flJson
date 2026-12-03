/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "flJson_SemanticTest_Tool.h"
#include <string.h>
#include <flJson.h>
#include <stdarg.h>

int FLJSON_SEMANTICTEST_CHECK_FAIL_CNT = 0;
int FLJSON_SEMANTICTEST_CHECK_SUC_CNT  = 0;

/* 颜色 */
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"



/**
 * 加载json文件  
 * json文件路径必须是基于/test/speed目录下的  
 * 字符串是动态分配的, 需要手动释放
 * 若分配失败, 返回 `NULL`
 */
char* LOAD_FILE(const char* json_dir) {
    /* 由于路径问题, 所有需要修改文件路径 */
    size_t head_dir_len = strlen(SOURCE_HEAD_PATH);       // SOURCE_HEAD_PATH 是当前整个项目的 `/test/grammar/` 文件夹的绝对路径
    size_t json_dir_len = strlen(json_dir);
    char real_dir[head_dir_len + json_dir_len + 1];
    sprintf(real_dir,  SOURCE_HEAD_PATH "%s", json_dir);
    
    /* 打开文件 */
    FILE* json_file = fopen(real_dir, "rb");
    if (json_file == NULL) {
        return NULL;
    }

    /* 复制内容到字符串中 */
    fseek(json_file, 0, SEEK_END);
    long json_file_len = ftell(json_file);
    fseek(json_file, 0, SEEK_SET);
    char* json_str = malloc(json_file_len + 1);
    if (json_str == NULL) {
        fclose(json_file);
        return NULL;
    }
    fread(json_str, 1, json_file_len, json_file);
    json_str[json_file_len] = '\0';

    fclose(json_file);

    return json_str;
}



static inline void PRINT_FAIL(const char* tag, const char* format, va_list l) {
    printf(COLOR_YELLOW " [%s] --- ", tag); 
    printf(COLOR_RED);
    vprintf(format, l);
    printf(COLOR_RESET);
    printf(" ---- %d\n", FLJSON_SEMANTICTEST_CHECK_FAIL_CNT + FLJSON_SEMANTICTEST_CHECK_SUC_CNT); 
}



/* 比较整型 */
static inline int cmpLongLong(long long val1, long long val2) {
    return val1 != val2;
}

/* 浮点数允许的误差 */
#define EPS 1e-9

static inline double absDouble(double val) {
    return val > 0 ? val : -val;
}

/* 比较浮点型(误差为 `1e-9` ) */
static inline int cmpDouble(double val1, double val2) {
    if (absDouble(val1 - val2) <= EPS) {
        return 0;
    } else {
        return 1;
    }
}

/* 比较字符串 */
static inline int cmpString(const char* val1, const char* val2) {
    return strcmp(val1, val2);
}

/* 比较布尔类型 */
static inline int cmpBool(bool val1, bool val2) {
    return val1 != val2;
}


/* 判断整型是否相同 */
void FLJSON_CHECK_JSON_L(flJson* j, long long l, const char* tag, const char* format, ...) {
    va_list list;
    va_start(list, format);

    if (j == NULL || 
        !flJson_CheckType(j, flJsonTypeLL) ||
        cmpLongLong(j->valLL_, l) != 0) {

            FLJSON_SEMANTICTEST_CHECK_FAIL_CNT++;
            PRINT_FAIL(tag, format, list);
        
    } else {
        FLJSON_SEMANTICTEST_CHECK_SUC_CNT++;
    }

    va_end(list);
}

/* 判断浮点型是否相同 */
void FLJSON_CHECK_JSON_D(flJson* j, double d, const char* tag, const char* format, ...) {
    va_list list;
    va_start(list, format);
    
    if (j == NULL || 
        !flJson_CheckType(j, flJsonTypeDouble) ||
        cmpDouble(j->valDouble_, d) != 0) {
    
            FLJSON_SEMANTICTEST_CHECK_FAIL_CNT++;
            PRINT_FAIL(tag, format, list);
        
    } else {
        FLJSON_SEMANTICTEST_CHECK_SUC_CNT++;
    }
    
    va_end(list);
    
}

/* 判断字符串型是否相同 */
void FLJSON_CHECK_JSON_S(flJson* j, const char* s, const char* tag, const char* format, ...) {
    va_list list;
    va_start(list, format);
    
    if (j == NULL || 
        !flJson_CheckType(j, flJsonTypeString) ||
        cmpString(j->valString_, s) != 0) {
    
            FLJSON_SEMANTICTEST_CHECK_FAIL_CNT++;
            PRINT_FAIL(tag, format, list);
        
    } else {
        FLJSON_SEMANTICTEST_CHECK_SUC_CNT++;
    }
    
    va_end(list);
    
}

/* 判断布尔型是否相同 */
void FLJSON_CHECK_JSON_B(flJson* j, bool b, const char* tag, const char* format, ...) {
    va_list list;
    va_start(list, format);
    
    if (j == NULL || 
        !flJson_CheckType(j, flJsonTypeBool) ||
        cmpBool(j->valBool_, b) != 0) {
    
            FLJSON_SEMANTICTEST_CHECK_FAIL_CNT++;
            PRINT_FAIL(tag, format, list);
        
    } else {
        FLJSON_SEMANTICTEST_CHECK_SUC_CNT++;
    }
    
    va_end(list);
    
}

/* 判断是否为空 */
void FLJSON_CHECK_JSON_N(flJson* j, const char* tag, const char* format, ...) {
    va_list list;
    va_start(list, format);
    
    if (j == NULL || 
        !flJson_CheckType(j, flJsonTypeNull)) {
    
            FLJSON_SEMANTICTEST_CHECK_FAIL_CNT++;
            PRINT_FAIL(tag, format, list);
        
    } else {
        FLJSON_SEMANTICTEST_CHECK_SUC_CNT++;
    }
    
    va_end(list);
    
}




/* 比较json是否相同(递归检查) */
static inline int cmpJson(flJson* j1, flJson* j2) {

    if (j1 == NULL && j2 == NULL) {
        return 0;
    } else if ((j1 == NULL && j2 != NULL) || (j1 != NULL && j2 == NULL)) {
        return 1;
    }

    if (j1->type_ != j2->type_) {
        return 1;
    }

    flJsonType t = j1->type_;

    int res = 1;
    switch (t) {

        case flJsonTypeNull:
            res = 0;
        break;

        case flJsonTypeBool: 
            res = cmpBool(j1->valBool_, j2->valBool_);
        break;

        case flJsonTypeDouble:
            res = cmpDouble(j1->valDouble_, j2->valDouble_);
        break;

        case flJsonTypeLL:
            res = cmpLongLong(j1->valLL_, j2->valLL_);
        break;

        case flJsonTypeString:
            res = cmpString(j1->valString_, j2->valString_);
        break;

        case flJsonTypeArray:
            if (flJsonArray_Size(j1) != flJsonArray_Size(j2)) {
                res = 1;
            } else {
                res = 0;

                size_t s = flJsonArray_Size(j1);
                for (size_t i = 0; i < s; i++) {
                    flJson* val1 = flJsonArray_Get(j1, i);
                    flJson* val2 = flJsonArray_Get(j2, i);
                    if (cmpJson(val1, val2) != 0) {
                        res = 1;
                        break;
                    }
                }
            }
        break;

        case flJsonTypeObject:
            if (flJsonObject_Size(j1) != flJsonObject_Size(j2)) {
                res = 1;
            } else {
                res = 0;

                flJsonObjectIter iter;
                flJsonObjectIter_Init(&iter, j1);
                while (flJsonObjectIter_HasCur(&iter)) {
                    const char* key = flJsonObjectIter_CurKey(&iter);

                    flJson* val1 = flJsonObjectIter_CurVal(&iter);
                    flJson* val2 = flJsonObject_Get(j2, key);

                    if (cmpJson(val1, val2) != 0) {
                        res = 1;
                        break;
                    }
                }
            }
        break;
    }

    return res;
}

/* 判断json是否相同 */
void FLJSON_CHECK_JSON_J(flJson* j1, flJson* j2, const char* tag, const char* format, ...) {
    va_list list;
    va_start(list, format);

    if (cmpJson(j1, j2) != 0) {
        FLJSON_SEMANTICTEST_CHECK_FAIL_CNT++;
        PRINT_FAIL(tag, format, list);
    } else {
        FLJSON_SEMANTICTEST_CHECK_SUC_CNT++;
    }

    va_end(list);
}