/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */

#ifndef FLJSON_SEMANTICTEST_TOOL_H
#define FLJSON_SEMANTICTEST_TOOL_H

#include <stdio.h>
#include <stdbool.h>
#include <flJson.h>

/* 检查失败的次数 */
extern int FLJSON_SEMANTICTEST_CHECK_FAIL_CNT;

/* 检查成功的次数 */
extern int FLJSON_SEMANTICTEST_CHECK_SUC_CNT;


extern char* LOAD_FILE(const char* json_dir);


extern void FLJSON_CHECK_JSON_L(flJson* j, long long l, const char* tag, const char* format, ...);
extern void FLJSON_CHECK_JSON_D(flJson* j, double d, const char* tag, const char* format, ...);
extern void FLJSON_CHECK_JSON_S(flJson* j, const char* s, const char* tag, const char* format, ...);
extern void FLJSON_CHECK_JSON_B(flJson* j, bool b, const char* tag, const char* format, ...);
extern void FLJSON_CHECK_JSON_N(flJson* j, const char* tag, const char* format, ...);
extern void FLJSON_CHECK_JSON_J(flJson* j1, flJson* j2, const char* tag, const char* format, ...);

#endif