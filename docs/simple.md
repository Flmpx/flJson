# 便捷API文档

> 注: 该部分函数易用性较好, 但风险和问题排查难度增加


## JSON链中最后一个节点的获取

```c
#include <flJsons.h>

/* Chain Node Type -- json链的节点类型  */
typedef enum flCNT {
    flCNT_END,              // 结尾
    flCNT_OBJ,              // 对象 -- Object
    flCNT_ARR               // 数组 -- Array
} flCNT;

/* JSON Chain Node Type(obj) and Key -- 对象型JSON节点类型和键(用于 `flJsonChain_Get()` 函数) */
#define flCNT_OBJ_K(key) flCNT_OBJ, (const char*)(key)

/* JSON Chain Node Type(arr) and Index -- 数组型JSON节点类型和下标(用于 `flJsonChain_Get()` 函数) */
#define flCNT_ARR_I(idx) flCNT_ARR, (size_t)(idx)

flJson* flJsonChain_Get(flJson* j, ...);
```

注意点如下:  
- 每个JSON节点都必须在前面先写明类型(`flCNT_ARR` 或 `flCNT_OBJ`), 然后便是 `key` 或者 `index` 了
- 注意 `index` 必须是 `size_t` 类型, 所以必须使用 `(size_t)index` 来进行强转, 但可以借助 `flCNT_OBJ_K` 或者 `flCNT_ARR_I` 这两个宏来使用该函数, 便可避免此问题
- 必须使用 `flCNT_END` 来结束, 即最后一个参数必须是 `flCNT_END`, 否则是**未定义行为**


**使用一个例子来理解或许是一个更好的选择**   

```json
{
    "first": {
        "name": "xiaoxiao",
        "numbers" : [
            1, 2, 3, 5, 98
        ],
        "last_watch": "2025"
    },

    "second": {
        "name": "huihui",
        "numbers" : [
            2, 3, 98, 77, 87
        ],
        "last_watch": "2027"
    }
}
```

若对 `first` 和 `second` 两个字段的 `numbers` 字段的下标为 `4` 的值进行比较, 最后打印最大的数字, 传统写法会很复杂, 故看下面的新写法      

<br>

来看新写法的第一种:   

```c
void printMax(flJson* root) {
    flJson* first = flJsonChain_Get(root, 
                                    flCNT_OBJ, "first",
                                    flCNT_OBJ, "numbers", 
                                    flCNT_ARR, (size_t)4, flCNT_END);

    flJson* second = flJsonChain_Get(root, 
                                    flCNT_OBJ, "second",
                                    flCNT_OBJ, "numbers", 
                                    flCNT_ARR, (size_t)4, flCNT_END);

    if (first != NULL && second != NULL) {
        long long a = *flJsonLL_Get(first);
        long long b = *flJsonLL_Get(second);
        printf("first = %lld, second = %lld, and Max is %lld\n", a, b, (a > b ? a : b));
    } else {
        printf("Unknown Error\n");
    }
}
```

第二种(使用 `flCNT_OBJ_K` 和 `flCNT_ARR_I` 这两个宏):   

```c
void printMax(flJson* root) {
    flJson* first = flJsonChain_Get(root, 
                                    flCNT_OBJ_K("first"),
                                    flCNT_OBJ_K("numbers"), 
                                    flCNT_ARR_I(4), flCNT_END);

    flJson* second = flJsonChain_Get(root, 
                                    flCNT_OBJ_K("second"),
                                    flCNT_OBJ_K("numbers"), 
                                    flCNT_ARR_I(4), flCNT_END);

    if (first != NULL && second != NULL) {
        long long a = *flJsonLL_Get(first);
        long long b = *flJsonLL_Get(second);
        printf("first = %lld, second = %lld, and Max is %lld\n", a, b, (a > b ? a : b));
    } else {
        printf("Unknown Error\n");
    }
}
```

> 新写法较传统写法更简洁和清晰, 但代价是格式固定, 且易出错


## Add函数

| 符号 | 对应类型 |
| --- | --- |
| `N` | `null` |
| `L` | `long long` |
| `S` | `string` |
| `D` | `double` |
| `B` | `boolean` |


### 向数组中直接插入基础类型JSON

```c
flRet flJsonArray_AddN(flJson* ja, size_t idx);
flRet flJsonArray_AddL(flJson* ja, long long l, size_t idx);
flRet flJsonArray_AddS(flJson* ja, const char* s, size_t idx);
flRet flJsonArray_AddD(flJson* ja, double d, size_t idx);
flRet flJsonArray_AddB(flJson* ja, bool b, size_t idx);
```

### 向对象中直接插入基础类型JSON

```c
flRet flJsonObject_AddN(flJson* jo, const char* key);
flRet flJsonObject_AddL(flJson* jo, const char* key, long long l);
flRet flJsonObject_AddS(flJson* jo, const char* key, const char* s);
flRet flJsonObject_AddD(flJson* jo, const char* key, double d);
flRet flJsonObject_AddB(flJson* jo, const char* key, bool b);
```

>  [!Note]  
>  使用这些函数等同于减少了创建基础类型JSON和处理错误的过程  
>  其返回类型与对应的 `Add()` 函数保持一致  
> 
