/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */


#include "../include/flJson.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <assert.h>

/* 引入hm_str */
#include <hm_str.h>

/****************************************************************************
 * 相关解析函数(中转函数除外)均采用创建带解析字符串的临时状态, 然后先进行解析
 * 如果解析失败, 不更新传入的带解析的字符串状态, 若成功则更新
 * 
 * 在解析的过程中, 如果要查看下一个或一段字符的内容, 首先要进行判断是否越界
 * 比如解析 `true` 那就的在解析之前写上 `if (now + 4 > tail) return NULL;`
 * 
 * 在部分逻辑简单的判断字符的循环中, 使用临时char变量来判断来减少指针解引次数
 ***************************************************************************/


/* 递归的深度限制 */
static const int MAX_RECURSIVE_DEEPTH_ = 256;

/* 当前待解析字符串的状态, tail 为尾指针, now 为当前指向 */
typedef struct BufStatus_ {
    const char* const tail;
    const char* now;
} BufStatus_;


static flJson* flJson_Parse_(BufStatus_* status, int depth);   

/* 忽略空白字符 */
static inline void ignoreSpace_(BufStatus_* status) {
    char ch = *(status->now);
    while (status->now < status->tail && 
          (ch == '\n' || ch == '\t' || ch == '\n' || ch == ' ' || ch == '\r')) {
            status->now++;
            ch = *(status->now);
    }
}

/* 判断递归深度是否过深 */
static inline bool isTooDeep_(int* depth) {
    (*depth)++;
    if (*depth > MAX_RECURSIVE_DEEPTH_) {
        return true;
    } else {
        return false;
    }
}

/* 16进制字符转为10进制, 若字符不合法, 返回-1 */
static inline int hexToInt_(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return -1;
}

/* Unicode 码点转 UTF-8 字节序列, 必须保证 out 字符串开始的时候全为 '\0', 返回写入的字符数 */
static inline int codePointToUtf8_(uint32_t cp, char* out) {
    if (cp == 0x0000    ||         // flJson拒绝\u0000
        cp > 0x10FFFF   ||          
       (cp >= 0xD800 && cp <= 0xDFFF)) {
        return 0;
    }

    if (cp <= 0x7F) {
        out[0] = (char)cp;

        return 1;
    } else if (cp <= 0x7FF) {
        out[0] = (char)(0xC0 | ((cp >> 6) & 0x1F));
        out[1] = (char)(0x80 | (cp & 0x3F));

        return 2;
    } else if (cp <= 0xFFFF) {
        out[0] = (char)(0xE0 | ((cp >> 12) & 0x0F));
        out[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out[2] = (char)(0x80 | (cp & 0x3F));

        return 3;
    } else if (cp <= 0x10FFFF) {
        out[0] = (char)(0xF0 | ((cp >> 18) & 0x07));
        out[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
        out[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out[3] = (char)(0x80 | (cp & 0x3F));

        return 4;
    }

}

/* 解析字符串中的 Unicode 码点, 需要保证 in 全是 '\0', 解析出错返回 `NULL`, 正确就返回 in 本身 */
static char* parseUnicode_(BufStatus_* status, char* in) {
    /* 由于是在字符串里面, 不可以跳过空白字符 */

    BufStatus_ status_tmp = *status;   // 创建临时状态信息

    if (status_tmp.now + 6 > status_tmp.tail) return NULL;  // \u0000为六个字符

    if (*status_tmp.now != '\\') return NULL;
    status_tmp.now++;
    if (*status_tmp.now != 'u') return NULL;
    status_tmp.now++;

    uint32_t code_point = 0;
    for (int i = 0; i < 4; i++) {
        int v = hexToInt_(*status_tmp.now++);
        if (v == -1) {
            return NULL;
        }
        code_point = (code_point << 4) | v; 
    }

    /* 高位标记 */
    if (code_point >= 0xD800 && code_point <= 0xDBFF) {

        if (status_tmp.now + 6 > status_tmp.tail) return NULL;

        if (*status_tmp.now != '\\') return NULL;
        status_tmp.now++;    
        if (*status_tmp.now != 'u') return NULL;
        status_tmp.now++;
        
        uint32_t low = 0;
        for (int i = 0; i < 4; i++) {
            int v = hexToInt_(*status_tmp.now++);
            if (v == -1) {
                return NULL;
            }
            low = (low << 4) | v; 
        }

        if (!(low >= 0xDC00 && low <= 0xDFFF)) {
            return NULL;
        }

        code_point = 0x10000 + ((code_point - 0xD800) << 10) + (low - 0xDC00);

    } else if (code_point >= 0xDC00 && code_point <= 0xDFFF) {        // 孤立的低位
        return NULL;
    }

    if (codePointToUtf8_(code_point, in) <= 0) {
        return NULL;
    }

    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return in;
}

/* 解析字符串型JSON, 异常返回 `NULL` */
static char* parseStr_(BufStatus_* status) {
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;   // 创建临时状态信息

    if (status_tmp.now + 1 > status_tmp.tail) return NULL;

    if (*status_tmp.now != '\"') return NULL;
    status_tmp.now++;

    if (status_tmp.now + 1 > status_tmp.tail) return NULL;

    hm_str str;
    if (hm_str_init_reserve(&str, 17) != hm_str_ret_suc) {
        return NULL;
    }

    char tmp[5] = "5201";       // 转码最多4个字节

    while (*status_tmp.now != '\"') {
        memset(tmp, 0, sizeof(tmp));        // 全部置零, 以便通过append函数插入
        
        /* 非法字符 */
        if (*status_tmp.now >= 0x00 && *status_tmp.now <= 0x1F) {
            hm_str_free(&str);
            return NULL;
        }

        /* 发现转义 */
        if (*status_tmp.now == '\\') {

            status_tmp.now++;
            if (status_tmp.now + 1 > status_tmp.tail) {
                hm_str_free(&str);
                return NULL;
            }

            switch (*status_tmp.now) {
                case 'b':   tmp[0] = '\b'; break;
                case 'f':   tmp[0] = '\f'; break;
                case 'n':   tmp[0] = '\n'; break;
                case 'r':   tmp[0] = '\r'; break;
                case 't':   tmp[0] = '\t'; break;
                case '\"':  tmp[0] = '\"'; break;
                case '\\':  tmp[0] = '\\'; break;
                case '/':   tmp[0] = '/' ; break;
                case 'u':
                    status_tmp.now--;       // 退回到\, 函数 parseUnicode_() 会检查是否有 \u
                    if (parseUnicode_(&status_tmp, tmp) == NULL) {
                        hm_str_free(&str);
                        return NULL;
                    }
                    status_tmp.now--;       //由于 ParseUnicode_() 函数会跳到 \uxxxx 的后面去, 所以要跳回来
                break;
                default:
                    hm_str_free(&str);
                    return NULL;
            }
        } else {
            tmp[0] = *status_tmp.now;
        }

        /* 拼接字符串 */
        if (hm_str_append(&str, tmp, strlen(tmp)) != hm_str_ret_suc) {
            hm_str_free(&str);
            return NULL;
        }

        status_tmp.now++;           // 当前字符解析完成, 跳到下一个
        if (status_tmp.now + 1 > status_tmp.tail) {
            hm_str_free(&str);
            return NULL;
        }

    }

    status_tmp.now++;
    
    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return hm_str_pop(&str);
}

/* 解析整型JSON, 异常返回 `NULL` */
static flJson* flJsonLL_Parse_(BufStatus_* status) {
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 1 > status_tmp.tail) return NULL;
    
    
    /* 由于 strtoll() 函数没法根据 len 来解析数字, 故创建小型缓冲区 */
    const char* tmp = status_tmp.now;

    /* 创建临时 char 变量来判断 */
    char ch = *tmp;     
    while (tmp < status_tmp.tail && 
          ((ch >= '0' && ch <= '9') || ch == '-')) {
            tmp++;
            ch = *tmp;
    }
    char* start = (char*)malloc(tmp - status_tmp.now + 1);
    if (start == NULL) {
        return NULL;
    }
    memcpy(start, status_tmp.now, tmp - status_tmp.now);
    start[tmp - status_tmp.now] = '\0';


    
    const char* now = start;

    /* 前导判断 */
    if (*now == '-') now++;     // 为负号, 跳过
    if (*now >= '0' && *now <= '9') {

        /* 防止前导 0, 比如 `-01`, `001`, `00` */
        if (*now == '0' &&     
           (*(now + 1) >= '0' && *(now + 1) <= '9')) {
            free(start);
            return NULL;
        }

    } else {
        /* 防止 `-` 或者无数字 */
        free(start);
        return NULL;
    }

    
    char* end = NULL;
    long long valLL = strtoll(start, &end, 10);
    status_tmp.now += end - start;
    free(start);

    flJson* ret = flJsonLL_New(valLL);
    if (ret == NULL) {
        return NULL;
    }
    
    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return ret;
}

/* 解析浮点型JSON, 异常返回 `NULL` */
static flJson* flJsonDouble_Parse_(BufStatus_* status) {
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 1 > status_tmp.tail) return NULL;


    /* 由于 strtod() 函数没法根据 len 来解析数字, 故创建小型缓冲区 */
    const char* tmp = status_tmp.now;

    /* 创建临时 char 变量来判断 */
    char ch = *tmp;         
    while (tmp < status_tmp.tail && 
          ((ch >= '0' && ch <= '9') || ch == '-' || ch == '+' || ch == 'e' || ch == 'E' || ch == '.')) {
            tmp++;
            ch = *tmp;
    }
    char* start = (char*)malloc(tmp - status_tmp.now + 1);
    if (start == NULL) {
        return NULL;
    }
    memcpy(start, status_tmp.now, tmp - status_tmp.now);
    start[tmp - status_tmp.now] = '\0';

    
    const char* now = start;

    /* 前导判断 */
    if (*now == '-') now++;     // 为负号, 跳过
    if (*now >= '0' && *now <= '9') {

        /* 防止前导 0, 比如 `-01`, `001`, `00` */
        if (*now == '0' && 
            *(now + 1) >= '0' && *(now + 1) <= '9') {
            free(start);
            return NULL;
        }

    } else {
        /* 防止 `-` 或者无数字 */
        free(start);
        return NULL;
    }

    /* 判断.后面必须是数字以及 e/E 后面必须有至少一个数字(可以有 `+-` ) */

    /* 使用临时 char 变量来判断 */
    ch = *now;
    while (true) {

        if ((ch >= '0' && ch <= '9') || ch == '-' || ch == '+' ) {
            now++;
            ch = *now;
        } else if (ch == '.') {
            now++;
            ch = *now;
            /* 小数点后面必须要有数 */
            if (!(ch >= '0' && ch <= '9')) {
                free(start);
                return NULL;
            }

        } else if (ch == 'e' || ch == 'E') {
            now++;
            ch = *now;
            if (ch == '+' || ch == '-') now++;

            ch = *now;
            /* e/E(+-) 后面必须要有数 */
            if (!(ch >= '0' && ch <= '9')) {
                free(start);
                return NULL;
            }
        } else {
            break;
        }
        
    }



    char* end = NULL;
    double valDouble = strtod(start, &end);
    status_tmp.now += end - start;
    free(start);


    flJson* ret = flJsonDouble_New(valDouble);
    if (ret == NULL) {
        return NULL;
    }
    
    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return ret;
}


/* 解析字符串型JSON, 异常返回 `NULL` */
static flJson* flJsonString_Parse_(BufStatus_* status) {
    ignoreSpace_(status);  

    BufStatus_ status_tmp = *status;
    
    if (status_tmp.now + 1 > status_tmp.tail) return NULL;
    
    char* str = parseStr_(&status_tmp);

    if (str == NULL) {
        return NULL;
    }
    
    flJson* ret = flJsonString_New(str);
    if (ret == NULL) {
        free(str);
        return NULL;
    }

    
    /* 解析成功, 更新状态并返回 */
    free(str);
    status->now = status_tmp.now;
    return ret;
}

/* 解析空JSON, 异常返回 `NULL` */
static flJson* flJsonNull_Parse_(BufStatus_* status) {
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 4 > status_tmp.tail) return NULL;

    int cmp_res = strncmp(status_tmp.now, "null", 4);

    if (cmp_res != 0) {
        return NULL;
    }
    status_tmp.now += 4;

    flJson* ret = flJsonNull_New();
    if (ret == NULL) {
        return NULL;
    }

    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return ret;    
}

/* 解析布尔型JSON(true), 异常返回 `NULL` */
static flJson* flJsonBoolTrue_Parse_(BufStatus_* status) {
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 4 > status_tmp.tail) return NULL;

    int cmp_res = strncmp(status_tmp.now, "true", 4);

    if (cmp_res != 0) {
        return NULL;
    }
    status_tmp.now += 4;

    flJson* ret = flJsonBool_New(true);
    if (ret == NULL) {
        return NULL;
    }

    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return ret;  
}

/* 解析布尔型JSON(false), 异常返回 `NULL` */
static flJson* flJsonBoolFalse_Parse_(BufStatus_* status) {
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 5 > status_tmp.tail) return NULL;

    int cmp_res = strncmp(status_tmp.now, "false", 5);

    if (cmp_res != 0) {
        return NULL;
    }
    status_tmp.now += 5;

    flJson* ret = flJsonBool_New(false);
    if (ret == NULL) {
        return NULL;
    }

    /* 解析成功, 更新状态并返回 */
    status->now = status_tmp.now;
    return ret;  
}

/* 解析对象型JSON, 异常返回 `NULL`, json 深度++ */
static flJson* flJsonObject_Parse_(BufStatus_* status, int depth) {
    if (isTooDeep_(&depth)) {
        return NULL;
    }
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 2 > status_tmp.tail) return NULL;

    if (*status_tmp.now != '{') return NULL;
    status_tmp.now++;

    flJson* obj = flJsonObject_New();
    if (obj == NULL) {
        return NULL;
    }

    ignoreSpace_(&status_tmp);

    if (status_tmp.now + 1 > status_tmp.tail) {
        flJson_UnRef(obj);
        return NULL;
    }
    if (*status_tmp.now == '}') {
        /* 空 object */
        status_tmp.now++;
        status->now = status_tmp.now;
        return obj;
    }

    /* 解析出现了异常 */
    bool flag_err = false;
    do {
        /* 解析 key */
        char* key = parseStr_(&status_tmp);
        if (key == NULL) {
            flag_err = true;
            break;
        }

        ignoreSpace_(&status_tmp);

        if (status_tmp.now + 1 > status_tmp.tail) {
            free(key);
            flJson_UnRef(obj);
            return NULL;
        }
        if(*status_tmp.now != ':') {
            free(key);
            flag_err = true;
            break;
        }
        status_tmp.now++;

        /* 解析 json */
        flJson* j = flJson_Parse_(&status_tmp, depth);

        if (j == NULL) {
            flag_err = true;
            free(key);
            break;
        }

        /* 插入 */
        if (flJsonObject_Add(obj, key, j) == flRet_Suc) {
            free(key);  // 字符串为深拷贝
            flJson_UnRef(j);        // 已经有容器接管了, 可以解引了
        } else {
            free(key); // 字符串为深拷贝
            flJson_UnRef(j);        // 失败了自然要解引
            flag_err = true;
            break;
        }

        ignoreSpace_(&status_tmp);
        if (status_tmp.now + 1 > status_tmp.tail) {
            flJson_UnRef(obj);
            return NULL;
        }
    } while (*status_tmp.now == ',' && status_tmp.now++);   // 如果是逗号, 则跳过, 如果不是, 那个 statusTmp_.now 是不会加的


    if (flag_err || *status_tmp.now != '}') {
        flJson_UnRef(obj);
        return NULL;
    } else {
        status_tmp.now++;

        /* 解析成功, 更新状态并返回 */
        status->now = status_tmp.now;
        return obj;
    }
}

/* 解析数组型JSON, 异常返回 `NULL` json 深度++ */
static flJson* flJsonArray_Parse_(BufStatus_* status, int depth) {
    if (isTooDeep_(&depth)) {
        return NULL;
    }
    ignoreSpace_(status);

    BufStatus_ status_tmp = *status;

    if (status_tmp.now + 2 > status_tmp.tail) return NULL;

    if (*status_tmp.now != '[') return NULL;
    status_tmp.now++;

    flJson* arr = flJsonArray_New();
    if (arr == NULL) {
        return NULL;
    }

    ignoreSpace_(&status_tmp);

    if (status_tmp.now + 1 > status_tmp.tail) {
        flJson_UnRef(arr);
        return NULL;
    }
    if (*status_tmp.now == ']') {
        /* 空 array */
        status_tmp.now++;
        status->now = status_tmp.now;
        return arr;
    }

    /* 解析出现了异常 */
    bool flag_err = false;
    do {
        /* 解析 json */
        flJson* j = flJson_Parse_(&status_tmp, depth);
        if (j == NULL) {
            flag_err = true;
            break;
        }

        /* 插入 */
        if (flJsonArray_Add(arr, j, flJsonArray_Size(arr)) == flRet_Suc)  {
            flJson_UnRef(j);
        } else {
            flJson_UnRef(j);
            flag_err = true;
            break;
        }

        ignoreSpace_(&status_tmp);
        
        if (status_tmp.now + 1 > status_tmp.tail) {
            flJson_UnRef(arr);
            return NULL;
        }
    } while (*status_tmp.now == ',' && status_tmp.now++);   // 如果是逗号, 则跳过, 如果不是, 那个 statusTmp_.now 是不会加的

    if (flag_err || *status_tmp.now != ']') {
        flJson_UnRef(arr);
        return NULL;
    } else {
        status_tmp.now++;

        /* 解析成功, 更新状态并返回 */
        status->now = status_tmp.now;
        return arr;
    }
}

/* 解析JSON, 异常返回 `NULL` */
static flJson* flJson_Parse_(BufStatus_* status, int depth) {
    ignoreSpace_(status);

    /* 此处为中转站, 无需创建临时状态 */

    if (status->now + 1 > status->tail) return NULL;

    char head_ch = *status->now;

    switch (head_ch) {
        case 'n' : return flJsonNull_Parse_         (status);           // Null
        case 't' : return flJsonBoolTrue_Parse_     (status);           // True
        case 'f' : return flJsonBoolFalse_Parse_    (status);           // False
        case '\"': return flJsonString_Parse_       (status);           // String
        case '{' : return flJsonObject_Parse_       (status, depth);    // Object
        case '[' : return flJsonArray_Parse_        (status, depth);    // Array
        default  :
            /* Number */
            if ((head_ch >= '0' && head_ch <= '9') || head_ch == '-') {
                /* 判断是否位浮点数 */
                bool double_flag = false;
                const char* tmp = status->now;
                
                char ch = *tmp;
                while (tmp < status->tail) {
                    if ((ch >= '0' && ch <= '9') || ch == '-' || ch == '+') {
                        tmp++;
                        ch = *tmp;
                        continue;
                    } else if (ch == 'e' || ch == 'E' || ch == '.') {
                        double_flag = true;
                        break;
                    } else {
                        break;
                    }
                }

                if (double_flag) {
                    return flJsonDouble_Parse_(status);
                } else {
                    return flJsonLL_Parse_(status);
                }
                
            }

            /* Error */
            return NULL;
            break;
    }
}


/**
 * 解析字符串并将其转化为JSON树
 * 
 * @return - 若解析出错, 返回 `NULL`
 */
flJson* flJson_Parse(const char* str) {
    assert(str != NULL);

    /* 带解析的字符串初始状态 */
    BufStatus_ start_status = {
        .tail = str + strlen(str),
        .now = str
    };
    flJson* ret = flJson_Parse_(&start_status, 0);

    ignoreSpace_(&start_status);

    if (ret == NULL) {
        return NULL;
    } else if (start_status.now < start_status.tail){
        flJson_UnRef(ret);
        return NULL;
    } else {
        return ret;
    }
}

/**
 * 解析指定长度字符串并将其转化为JSON树
 * 
 * @return - 若解析出错, 返回 `NULL`
 */
flJson* flJson_ParseWithLength(const char* str, size_t len) {
    assert(str != NULL);

    /* 带解析的字符串初始状态 */
    BufStatus_ start_status = {
        .tail = str + len,
        .now = str
    };
    flJson* ret = flJson_Parse_(&start_status, 0);

    ignoreSpace_(&start_status);

    if (ret == NULL) {
        return NULL;
    } else if (start_status.now < start_status.tail){
        /* 解析完成后应该到达尾指针, 如果不是, 说明错误 */
        flJson_UnRef(ret);
        return NULL;
    } else {
        return ret;
    }
}
