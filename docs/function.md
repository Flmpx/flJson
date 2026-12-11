# API文档

> 由于对应的 [C文件](../src/flJson.c) 和 [头文件](../include/flJson.h) 中都有相关的注释, 通过 CMake 拉取时会自带, 故此文档只介绍重点


## JSON类型的判断

```c
bool flJson_CheckType(const flJson* j, flJsonType type);
```

由于JSON的每种类型单独占一个bit, 理论上是可以一次判断多种的, 但该用法似乎没有用处  


## 不同类型JSON的操作函数

### 空

```c
flJson* flJsonNull_New();
```

空JSON只有 **创建** 的功能, 设计其他功能意义不大  
可以使用 [JSON类型的判断](#json类型的判断) 进行判断是否为空JSON  


### 整型


```c
flJson* flJsonLL_New(long long ll);
long long* flJsonLL_Get(flJson* jll);
```

整型JSON包括 **创建** 和 **获取** 的功能  
之所以 Get 函数返回指针, 好处有两点:  

- 获取的同时可以修改数据
- 返回NULL可以表示类型不匹配


### 浮点型

```c
flJson* flJsonDouble_New(double d);
double* flJsonDouble_Get(flJson* jd);
```

和 [整型JSON](#整型) 一样, 不过多赘述  


### 布尔型

```c
flJson* flJsonBool_New(bool b);
bool* flJsonBool_Get(flJson* jb);
```

和 [整型JSON](#整型) 一样, 不过多赘述  

### 字符串型

```c
flJson* flJsonString_New(const char* s);
char* flJsonString_Get(flJson* js);
```

字符串型JSON的创建函数会对传入的字符串 `s` 进行深拷贝   

Get函数返回的是字符串, 而不是字符串指针, 这和上面两个不一样, **不建议通过返回的字符串进行修改字符串**  


### 数组型

```c
/* 普通操作 */
flJson* flJsonArray_New();
size_t flJsonArray_Size(const flJson* ja);
flRet flJsonArray_Add(flJson* ja, flJson* j, size_t idx);
flJson* flJsonArray_Get(flJson* ja, size_t idx);
flRet flJsonArray_Del(flJson* ja, size_t idx);

/* 迭代 */
void flJsonArrayIter_Init(flJsonArrayIter* jai, const flJson* ja);
bool flJsonArrayIter_HasCur(flJsonArrayIter* jai);
flJson* flJsonArrayIter_Cur(flJsonArrayIter* jai);
void flJsonArrayIter_MoveNext(flJsonArrayIter* jai);
```

数组型JSON包括 **创建**, **获取元素个数**, **添加元素**, **获取元素** 和 **删除元素** 五个普通功能   

注意一下 Add 函数在传入的下标**大于**元素个数的时候默认插入到**数组尾部**  

关于迭代的函数最好一起通过一个循环使用, 而不是分开使用  

### 对象型

```c
/* 普通操作 */
flJson* flJsonObject_New();
size_t flJsonObject_Size(const flJson* jo);
flRet flJsonObject_Add(flJson* jo, const char* key, flJson* j);
flJson* flJsonObject_Get(flJson* jo, const char* key);
flRet flJsonObject_Del(flJson* jo, const char* key);

/* 迭代 */
void flJsonObjectIter_Init(flJsonObjectIter* joi, const flJson* jo);
bool flJsonObjectIter_HasCur(flJsonObjectIter* joi);
flJson* flJsonObjectIter_CurVal(flJsonObjectIter* joi);
const char* flJsonObjectIter_CurKey(flJsonObjectIter* joi);
void flJsonObjectIter_MoveNext(flJsonObjectIter* joi);
```

具备的功能和 [数组型JSON](#数组型) 一样   

注意一下 Add 函数在传入的 key 已经存在的话, 默认会替换掉该 key 对应的原有的JSON  

关于迭代的函数最好一起通过一个循环使用, 而不是分开使用  


## 增加/减少JSON节点的引用

```c
flJson* flJson_Ref(flJson* j);
void flJson_UnRef(flJson* j);
```

对JSON节点的内部引用计数进行增减操作, 若引用次数变为 0 , 自动释放内存  


## 字符串 --> JSON树



```c
flJson* flJson_Parse(const char* str);
flJson* flJson_ParseWithLength(const char* str, size_t len);
```

默认解析是通过字符串的结束标志 `\0` 来判断是否到达字符串结尾, 指定长度的则是自定义需要解析的长度    

其他注意事项:  

- 解析函数有递归深度限制, 不可解析嵌套过深的JSON文本, 否则返回 `NULL`
- 字符串类型(字符串型JSON或者对象型JSON中条目的key) 不支持 `\u0000`, 若有, 解析失败, 返回 `NULL`



## JSON树 --> 字符串

```c
char* flJson_Dump(const flJson* j);
```
转字符串函数具有递归深度限制, 无法转化过深的JSON树, 否则返回 `NULL`     
返回的字符串是动态分配的, 需要通过 `free()` 函数进行释放  
若内存分配失败, 返回 `NULL`  



> 注: 该文档涉及的函数在 Debug 模式下, 若传入空指针, 会断言失败
