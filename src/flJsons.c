#include "../include/flJsons.h"
#include <stdarg.h>

/**
 * 获取Json链的中一个节点
 * 
 * @note - 每个json节点都需要在前面先写明类型(`flCNT_ARR` 或 `flCNT_OBJ`), 然后便是 `key` 或者 `index` 了  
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