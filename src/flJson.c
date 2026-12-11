/*
 * Copyright (c) 2026 Flmpx
 * Licensed under MIT (see LICENSE).
 */


#define _XOPEN_SOURCE 700

#include "../include/flJson.h"
#include <string.h>
#include <assert.h>

/* 引入 hm_map 和 hm_arr */
#include <hm_map.h>
#include <hm_arr.h>



/* 对字符串进行 hash */
static inline size_t hashString_(const char* str) {
    size_t res = 5381;
    int c;
    while (c = *str++) {
        res = ((res << 5) + res) + c;
    }

    return res;
}

/* 将 Object 的内部信息 --> hm_map */
static inline void flObjectTohm_map_(flJson* jo, hm_map* m) {
    m->buckets = (hm_map_entry*)jo->valObject_.entrys_;
    m->buckets_status = (hm_map_entry_status*)jo->valObject_.status_;
    m->cmp_key = (hm_cmp)strcmp;
    m->free_key = (hm_free)free;
    m->free_val = (hm_free)flJson_UnRef;
    m->hash_key = (hm_hash)hashString_;
    m->len = jo->valObject_.cap_;
    m->size = jo->valObject_.size_;
}

/* 将 hm_map 的内部信息 --> Object */
static inline void hm_mapToflObject_(hm_map* m, flJson* jo) {
    jo->valObject_.cap_ = m->len;
    jo->valObject_.size_ = m->size;
    jo->valObject_.entrys_ = (void*)m->buckets;
    jo->valObject_.status_ = (int*)m->buckets_status;
}

/* 将 Array 的内部信息 --> hm_arr */
static inline void flArrayTohm_arr_(flJson* ja, hm_arr* a) {
    a->capacity = ja->valArray_.cap_;
    a->dynamic_grow = true;
    a->free_val = (hm_free)flJson_UnRef;
    a->size = ja->valArray_.size_;
    a->vals = (void**)ja->valArray_.array_;
}

/* 将 hm_arr 的内部信息 --> Array */
static inline void hm_arrToflArray_(hm_arr* a, flJson* ja) {
    ja->valArray_.array_ = a->vals;
    ja->valArray_.cap_ = a->capacity;
    ja->valArray_.size_ = a->size;
}

/* 将 ObjectIter 中的内部信息 --> hm_arr_iter */
static inline void flObjectIterTohm_map_iter_(flJsonObjectIter* joi, hm_map_iter* mi) {
    mi->buckets = joi->entrys_;
    mi->buckets_status = (hm_map_entry_status*)joi->status_;
    mi->index = joi->idx_;
    mi->len = joi->cap_;
}

/* 将 hm_arr_iter 中的内部信息 --> ObjectIter */
static inline void hm_map_iterToflObjectIter_(hm_map_iter* mi, flJsonObjectIter* joi) {
    joi->entrys_ = (void*)mi->buckets;
    joi->status_ = (int*)mi->buckets_status;
    joi->idx_ = mi->index;
    joi->cap_ = mi->len;
}



/**
 * 检测JSON的类型
 * 
 * @return - 若类型不匹配, 返回 false
 */
bool flJson_CheckType(const flJson* j, flJsonType type) {
    assert(j != NULL);

    return j->type_ & type;
}


/**
 * 创建空JSON
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonNull_New() {
    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }
    
    ret->type_ = flJsonTypeNull;
    ret->refCount_ = 1;

    return ret;
}


/**
 * 创建整型JSON
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonLL_New(long long ll) {
    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }

    ret->type_ = flJsonTypeLL;
    ret->refCount_ = 1;
    ret->valLL_ = ll;

    return ret;
}

/**
 * 获取整型JSON的内部数据指针
 * 
 * @return - 若类型错误, 返回 `NULL`
 */
long long* flJsonLL_Get(flJson* jll) {
    assert(jll != NULL);

    if(!flJson_CheckType(jll, flJsonTypeLL)) {
        return NULL;
    }

    return &(jll->valLL_);
}


/**
 * 创建浮点型JSON
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonDouble_New(double d) {
    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }
    
    ret->type_ = flJsonTypeDouble;
    ret->refCount_ = 1;
    ret->valDouble_ = d;

    return ret;
}

/**
 * 获取浮点型JSON的内部数据指针
 * 
 * @return - 若类型错误, 返回 `NULL`
 */
double* flJsonDouble_Get(flJson* jd) {
    assert(jd != NULL);
    
    if(!flJson_CheckType(jd, flJsonTypeDouble)) {
        return NULL;
    }

    return &(jd->valDouble_);
}


/**
 * 创建字符串型JSON
 * 
 * @note - 该函数对传入字符串进行深拷贝
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonString_New(const char* s) {
    assert(s != NULL);

    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }
    /* 复制字符串 */
    char* new_s = strdup(s);
    if (new_s == NULL) {
        free(ret);
        return NULL;
    }
    
    ret->type_ = flJsonTypeString;
    ret->refCount_ = 1;
    ret->valString_ = new_s;
    
    return ret;
}

/**
 * 获取字符串型JSON的内部数据
 * 
 * @return - 若类型错误, 返回 `NULL`
 */
char* flJsonString_Get(flJson* js) {
    assert(js != NULL);

    if(!flJson_CheckType(js, flJsonTypeString)) {
        return NULL;
    }

    return js->valString_;
}


/**
 * 创建布尔型JSON
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonBool_New(bool b) {
    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }
    
    ret->type_ = flJsonTypeBool;
    ret->refCount_ = 1;
    ret->valBool_ = b;

    return ret;
}

/**
 * 获取布尔型JSON的内部数据指针
 * 
 * @return - 若类型错误, 返回 `NULL`
 */
bool* flJsonBool_Get(flJson* jb) {
    assert(jb != NULL);

    if(!flJson_CheckType(jb, flJsonTypeBool)) {
        return NULL;
    }

    return &(jb->valBool_);
}


/**
 * 创建数组型JSON
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonArray_New() {
    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }
    
    ret->type_ = flJsonTypeArray;
    ret->refCount_ = 1;

    ret->valArray_.array_ = NULL;
    ret->valArray_.cap_ = 0;
    ret->valArray_.size_ = 0;
    
    return ret;
}

/**
 * 获取数组型JSON的元素个数
 * 
 * @return - 若类型不对, 返回 0
 */
size_t flJsonArray_Size(const flJson* ja) {
    assert(ja != NULL);

    if (!flJson_CheckType(ja, flJsonTypeArray)) {
        return 0;
    }

    return ja->valArray_.size_;
}

/**
 * 在数组指定位置插入JSON
 * 
 * @note - 若待插入的位置大于数组的大小, 函数会将JSON插入数组尾部
 * 
 * @return - 若插入成功, 返回 `flRet_Suc`  
 * @return - 若插入失败, 返回 `flRet_Error`  
 * @return - 若类型不对, 返回 `flRet_Warn`  
 * 
 * @warning - 不可以将上级JSON插入到下级JSON中
 */
flRet flJsonArray_Add(flJson* ja, flJson* j, size_t idx) {
    assert(ja != NULL);
    assert(j != NULL);

    if (!flJson_CheckType(ja, flJsonTypeArray)) {
        return flRet_Warn;
    }

    size_t s = ja->valArray_.size_;
    /* 自动矫正 */
    idx = idx > s ? s : idx;

    hm_arr arr;
    flArrayTohm_arr_(ja, &arr);       // 转化

    hm_arr_ret retCode = hm_arr_insert(&arr, j, idx);

    if (retCode != hm_arr_ret_suc) {
        return flRet_Error;
    } else {
        j->refCount_++;
        hm_arrToflArray_(&arr, ja);    // 转化
        return flRet_Suc;
    }
}

/**
 * 删除数组型JSON指定下标的JSON
 * 
 * @return - 若删除成功, 返回 `flRet_Suc`
 * @return - 若下标不合法, 返回 `flRet_None`
 * @return - 若类型不对, 返回 `flRet_Warn`
 */
flRet flJsonArray_Del(flJson* ja, size_t idx) {
    assert(ja != NULL);

    if (!flJson_CheckType(ja, flJsonTypeArray)) {
        return flRet_Warn;
    }

    if (idx > ja->valArray_.size_) {
        return flRet_None;
    }

    hm_arr arr;
    flArrayTohm_arr_(ja, &arr);

    hm_arr_del(&arr, idx);

    hm_arrToflArray_(&arr, ja);

    return flRet_Suc;
}

/**
 * 获取数组型JSON指定位置的JSON
 * 
 * @note - 返回的JSON不增加引用次数
 * 
 * @return - 若下标不合法, 返回 `NULL`
 * @return - 若类型不对, 返回 `NULL`
 */
flJson* flJsonArray_Get(flJson* ja, size_t idx) {
    assert(ja != NULL);

    if (!flJson_CheckType(ja, flJsonTypeArray)) {
        return NULL;
    }

    hm_arr arr;
    flArrayTohm_arr_(ja, &arr);

    flJson* ret = hm_arr_get(&arr, idx);

    if (ret == NULL) {
        return NULL;
    } else {
        return ret;
    }
}

/**
 * 初始化数组型JSON迭代器
 */
void flJsonArrayIter_Init(flJsonArrayIter* jai, const flJson* ja) {
    assert(jai != NULL);
    assert(ja != NULL);

    jai->array_ = ja->valArray_.array_;
    jai->size_ = ja->valArray_.size_;
    jai->idx_ = 0;
}

/**
 * 数组型JSON迭代器的当前指向是否有效
 */
bool flJsonArrayIter_HasCur(flJsonArrayIter* jai) {
    assert(jai != NULL);

    return jai->idx_ < jai->size_;
} 

/**
 * 获取当前数组型JSON迭代器所指向的JSON
 * 
 * @note - 返回的JSON不增加引用次数
 * 
 * @return - 若当前指向无效, 返回 `NULL`
 */
flJson* flJsonArrayIter_Cur(flJsonArrayIter* jai) {
    assert(jai != NULL);

    if (flJsonArrayIter_HasCur(jai)) {
        return jai->array_[jai->idx_];
    } else {
        return NULL;
    }
}

/**
 * 将数组型JSON迭代器的指向移至下一个位置
 */
void flJsonArrayIter_MoveNext(flJsonArrayIter* jai) {
    assert(jai != NULL);

    if (jai->idx_ < jai->size_) {
        (jai->idx_)++;
    }
}


/**
 * 创建对象型JSON
 * 
 * @return - 若创建失败, 返回 `NULL`
 */
flJson* flJsonObject_New() {
    flJson* ret = (flJson*)malloc(sizeof(flJson));
    if (ret == NULL) {
        return NULL;
    }
    
    ret->type_ = flJsonTypeObject;
    ret->refCount_ = 1;

    ret->valObject_.cap_ = 0;
    ret->valObject_.entrys_ = NULL;
    ret->valObject_.status_ = NULL;
    ret->valObject_.size_ = 0;

    return ret;
}

/**
 * 获取对象型JSON的元素个数
 * 
 * @return - 若类型不对, 返回 0
 */
size_t flJsonObject_Size(const flJson* jo) {
    assert(jo != NULL);

    if (!flJson_CheckType(jo, flJsonTypeObject)) {
        return 0;
    }
    
    return jo->valObject_.size_;
} 

/**
 * 添加条目(key和JSON)到对象型JSON中
 * 
 * @note - 若有重复键, 该函数直接替换掉原有JSON
 * @note - 若既是重复键, 同时插入的JSON节点的地址和内部一致, 该函数等同于什么也没做
 * 
 * @return - 若插入成功, 返回 `flRet_Suc`
 * @return - 若插入失败, 返回 `flRet_Error`
 * @return - 若类型不对, 返回 `flRet_Warn`
 * 
 * @warning - 不可以将上级JSON插入到下级JSON中
 */
flRet flJsonObject_Add(flJson* jo, const char* key, flJson* j) {
    assert(jo != NULL);
    assert(key != NULL);
    assert(j != NULL);

    if (!flJson_CheckType(jo, flJsonTypeObject)) {
        return flRet_Warn;
    }

    char* new_s = strdup(key);
    if (new_s == NULL) {
        return flRet_Error;
    }

    hm_map map;
    flObjectTohm_map_(jo, &map);

    hm_map_ret retCode = hm_map_insert(&map, new_s, j);

    if (retCode == hm_map_ret_error) {
        free(new_s);
        return flRet_Error;
    } else if (retCode == hm_map_ret_existed) {
        /* 重复键处理 */
        hm_map_entry* tmp = hm_map_get_entry(&map, (void*)key);
        free(new_s);

        if (j != tmp->val) {
            /* 只有插入的不是相同的才更新 */
            flJson_UnRef(tmp->val); // 删掉旧的

            tmp->val = j;

            j->refCount_++;
        }
    } else {
        /* 正常插入 */
        j->refCount_++;
    }
    hm_mapToflObject_(&map, jo);
    
    return flRet_Suc;
}

/**
 * 删除对象型JSON中的条目(key和JSON)
 * 
 * @return - 若删除成功, 返回 `flRet_Suc`
 * @return - 若键不存在, 返回 `flRet_None`
 * @return - 若类型不对, 返回 `flRet_Warn`
 */
flRet flJsonObject_Del(flJson* jo, const char* key) {
    assert(jo != NULL);
    assert(key != NULL);

    if (!flJson_CheckType(jo, flJsonTypeObject)) {
        return flRet_Warn;
    }

    hm_map map;
    flObjectTohm_map_(jo, &map);

    hm_map_ret retCode = hm_map_del(&map, (void*)key);
    
    if (retCode == hm_map_ret_none) {
        return flRet_None;
    } else {
        return flRet_Suc;
    }
}

/**
 * 获取对象型JSON中的指定键的JSON
 * 
 * @note - 返回的JSON不增加引用次数
 * 
 * @return - 若键不存在, 返回 `NULL`
 * @return - 若类型不对, 返回 `NULL`
 */
flJson* flJsonObject_Get(flJson* jo, const char* key) {
    assert(jo != NULL);
    assert(key != NULL);

    if (!flJson_CheckType(jo, flJsonTypeObject)) {
        return NULL;
    }

    hm_map map;
    flObjectTohm_map_(jo, &map);

    flJson* ret = hm_map_get(&map, (void*)key).val;

    if (ret == NULL) {
        return NULL;
    } else {
        return ret;
    }
}

/**
 * 初始化对象型JSON迭代器
 */
void flJsonObjectIter_Init(flJsonObjectIter* joi, const flJson* jo) {
    assert(joi != NULL);
    assert(jo != NULL);

    joi->cap_ = jo->valObject_.cap_;
    joi->entrys_ = jo->valObject_.entrys_;
    joi->idx_ = 0;
    joi->status_ = jo->valObject_.status_;
}

/**
 * 对象型JSON迭代器的当前指向是否有效
 */
bool flJsonObjectIter_HasCur(flJsonObjectIter* joi) {
    assert(joi != NULL);

    /* 由于 hashTable 不支持随机访问, 所有不能简单的判断当前指向是否有效 */

    hm_map_iter it;
    flObjectIterTohm_map_iter_(joi, &it);
    bool ret = hm_map_iter_has_cur(&it);
    hm_map_iterToflObjectIter_(&it, joi);

    return ret;
}

/**
 * 获取当前对象型JSON迭代器所指向的条目的JSON
 * 
 * @note - 返回的JSON不增加引用次数
 * 
 * @return - 若当前指向无效, 返回 `NULL`
 */
flJson* flJsonObjectIter_CurVal(flJsonObjectIter* joi) {
    assert(joi != NULL);

    hm_map_iter it;
    flObjectIterTohm_map_iter_(joi, &it);
    flJson* ret = hm_map_iter_cur(&it).val;
    hm_map_iterToflObjectIter_(&it, joi);

    return ret;
}

/**
 * 获取当前对象型JSON迭代器所指向的条目的key
 * 
 * @return - 若当前指向无效, 返回 `NULL`
 */
const char* flJsonObjectIter_CurKey(flJsonObjectIter* joi) {
    assert(joi != NULL);

    hm_map_iter it;
    flObjectIterTohm_map_iter_(joi, &it);
    const char* ret = hm_map_iter_cur(&it).key;
    hm_map_iterToflObjectIter_(&it, joi);

    return ret;
}

/**
 * 将对象型JSON迭代器的指向移至下一个位置
 */
void flJsonObjectIter_MoveNext(flJsonObjectIter* joi) {
    assert(joi != NULL);

    hm_map_iter it;
    flObjectIterTohm_map_iter_(joi, &it);
    hm_map_iter_move_next(&it);
    hm_map_iterToflObjectIter_(&it, joi);
}

/* 释放数组型JSON, 等同于直接调用 `hm_arr_free()` */
static inline void flArray_Free_(flJson* ja) {
    hm_arr arr;
    flArrayTohm_arr_(ja, &arr);

    hm_arr_free(&arr);
}

/* 释放对象型JSON, 等同于直接调用 `hm_map_free()` */
static inline void flObject_Free_(flJson* jo) {
    hm_map map;
    flObjectTohm_map_(jo, &map);

    hm_map_free(&map);
}

/**
 * 减少JSON节点的引用
 */
void flJson_UnRef(flJson* j) {
    if (j == NULL || j->refCount_ == 0) return;

    j->refCount_--;

    if (j->refCount_ == 0) {
        /* 仅 string, object, array 需特殊处理 */
        switch (j->type_) {
            case flJsonTypeString: free(j->valString_);             break;
            case flJsonTypeObject: flObject_Free_(j);                break;
            case flJsonTypeArray:  flArray_Free_(j);                 break;
        }
        free(j);
    }   
}

/**
 * 增加JSON节点的引用
 */
flJson* flJson_Ref(flJson* j) {
    if (j == NULL) return NULL;
    j->refCount_++;

    return j;
}
