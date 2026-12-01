/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#include "tool/flJson_SemanticTest_Tool.h"
#include <stdio.h>


static void SEMANTICTEST_FROM_flmpx_str() {
    const char* dir = "flmpx/str.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    FLJSON_CHECK_JSON_S(json, "Hi, I'm Flmpx", "flmpx", "str is different in file %s", dir);

    flJson_UnRef(json);
    free(str);
}

static void SEMANTICTEST_FROM_flmpx_null() {
    const char* dir = "flmpx/null.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    FLJSON_CHECK_JSON_N(json, "flmpx", "json isn't null in file %s", dir);

    flJson_UnRef(json);
    free(str);
}

static void SEMANTICTEST_FROM_flmpx_longlong() {
    const char* dir = "flmpx/longlong.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    FLJSON_CHECK_JSON_L(json, 99999, "flmpx", "integer is different in file %s", dir);

    flJson_UnRef(json);
    free(str);
}

static void SEMANTICTEST_FROM_flmpx_double() {
    const char* dir = "flmpx/double.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    FLJSON_CHECK_JSON_D(json, 123.987, "float number is different in file %s", dir);

    flJson_UnRef(json);
    free(str);
}

static void SEMANTICTEST_FROM_flmpx_boolean() {
    const char* dir = "flmpx/boolean.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    FLJSON_CHECK_JSON_B(json, true, "boolean is different in file %s", dir);

    flJson_UnRef(json);
    free(str);
}

static void SEMANTICTEST_FROM_flmpx_arr() {
    const char* dir = "flmpx/arr.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    const int NUM = 5;

    flJson* children[NUM];
    for (int i = 0; i < NUM; i++) {
        children[i] = flJsonArray_Get(json, i);
    }


    FLJSON_CHECK_JSON_S(children[0], "12", "flmpx", "arr[%d] is different in file %s", 0, dir);
    FLJSON_CHECK_JSON_L(children[1], 12, "flmpx", "arr[%d] is different in file %s", 1, dir);
    FLJSON_CHECK_JSON_B(children[2], true, "flmpx", "arr[%d] is different in file %s", 2, dir);
    FLJSON_CHECK_JSON_N(children[3], "flmpx", "arr[%d] is different in file %s", 3, dir);
    FLJSON_CHECK_JSON_D(children[4], 13.14, "flmpx", "arr[%d] is different in file %s", 4, dir);

    flJson_UnRef(json);
    for (int i = 0; i < NUM; i++) {
        flJson_UnRef(children[i]);
    }
    free(str);
}

static void SEMANTICTEST_FROM_flmpx_obj() {
    const char* dir = "flmpx/obj.json";
    char* str = LOAD_FILE(dir);
    flJson* json = flJson_Parse(str);

    const char* keys[] = {"longlong", "double", "string", "boolean", "null", "andme"};
    const int NUM = sizeof(keys) / sizeof(const char*);

    flJson* children[NUM];
    for (int i = 0; i < NUM; i++) {
        children[i] = flJsonObject_Get(json, keys[i]);
    }

    FLJSON_CHECK_JSON_L(children[0], 1324, "flmpx", "val[%s] is different in file %s", keys[0], dir);
    FLJSON_CHECK_JSON_D(children[1], 13.78, "flmpx", "val[%s] is different in file %s", keys[1], dir);
    FLJSON_CHECK_JSON_S(children[2], "x l\"n   et\nlin  ux\nw  indows\t", "flmpx", "val[%s] is different in file %s", keys[2], dir);
    FLJSON_CHECK_JSON_B(children[3], false, "flmpx", "val[%s] is different in file %s", keys[3], dir);
    FLJSON_CHECK_JSON_N(children[4], "flmpx", "val[%s] is different in file %s", keys[4], dir);
    FLJSON_CHECK_JSON_S(children[5], "flmpx", "flmpx", "val[%s] is different in file %s", keys[5], dir);

    flJson_UnRef(json);
    for (int i = 0; i < NUM; i++) {
        flJson_UnRef(children[i]);
    }
    free(str);
}

static void SEMANTICTEST_FROM_flmpx() {
    SEMANTICTEST_FROM_flmpx_str();
    SEMANTICTEST_FROM_flmpx_null();
    SEMANTICTEST_FROM_flmpx_longlong();
    SEMANTICTEST_FROM_flmpx_double();
    SEMANTICTEST_FROM_flmpx_boolean();
    SEMANTICTEST_FROM_flmpx_arr();
    SEMANTICTEST_FROM_flmpx_obj();
}


int main()
{
    SEMANTICTEST_FROM_flmpx();   

    /* 打印结果 */
    printf("****All: %d, SemanticSuccess: %d,  SemanticFailure: %d.****\n", FLJSON_SEMANTICTEST_CHECK_SUC_CNT + FLJSON_SEMANTICTEST_CHECK_FAIL_CNT, 
                                                                            FLJSON_SEMANTICTEST_CHECK_SUC_CNT,  FLJSON_SEMANTICTEST_CHECK_FAIL_CNT);
    return 0;
}